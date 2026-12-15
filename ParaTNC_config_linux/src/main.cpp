#include "mainAuxFunctions.h"

#include "../shared/config/ConfigVer0.h"
#include "../shared/config/SoftwareToConfigVersion.h"
#include "../shared/event_log.h"
#include "../shared/kiss_communication_service_ids.h"
#include "../shared/services/SrvEraseStartupConfig.h"
#include "../shared/services/SrvGetRunningConfig.h"
#include "../shared/services/SrvGetVersionAndId.h"
#include "../shared/services/SrvReadDid.h"
#include "../shared/services/SrvReadMemory.h"
#include "../shared/services/SrvReset.h"
#include "../shared/services/SrvRoutineControl.h"
#include "../shared/services/SrvSendStartupConfig.h"

/// ==================================================================================================
///	INCLUDES for application specific things
/// ==================================================================================================
#include "BatchConfig_t.h"
#include "ConfigExporter.h"
#include "ConfigImporter.h"
#include "EventDescriptionsStorage.hpp"
#include "LogDumper.h"
#include "Routines.hpp"
#include "TimeTools.h"
#include "did_decoder/DescriptionIniFileReader.h"
#include "did_decoder/DidDecoder.h"
#include "serial/Serial.h"
#include "serial/SerialPromptUserForPort.h"
#include "serial/SerialRxBackgroundWorker.h"

/// ==================================================================================================
///	INCLUDES for NCurses user interface
/// ==================================================================================================
#include "gui_ncurses/MainGui.h"

/// ==================================================================================================
///	INCLUDES for standard libraries
/// ==================================================================================================
#include <iomanip>
#include <iostream>
#include <memory>
#include <semaphore.h>
#include <vector>

#define PRINT_RAW_DID (didPrintResponse || !didIniAvailable)

/// ==================================================================================================
///	GLOBAL VARIABLES
/// ==================================================================================================

std::map<uint8_t, IService *> callbackMap;

Serial s;

SrvGetRunningConfig srvRunningConfig;
SrvGetVersionAndId srvGetVersion;
SrvEraseStartupConfig srvEraseConfig;
SrvSendStartupConfig srvSendStartupConfig (128);
SrvReadDid srvReadDid;
SrvReadMemory srvReadMemory;
SrvReset srvReset;
SrvRoutineControl srvRoutineControl;

// Declaration of thread condition variable
sem_t cond1;

// declaring mutex
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

std::string str;

std::shared_ptr<IConfigurationManager> configManager;

std::unique_ptr<EventDescriptionsStorage> jsonEvents (nullptr);

/**
 * List of DIDs to be read in default batch. Filled with IDs from INI description file
 * or initialized with array @link{fixedDidList} if this file is not available
 */
std::vector<uint16_t> didList;

uint32_t logAreaStart = 0;
uint32_t logAreaEnd = 0;
uint32_t logOldestEntry = 0;
uint32_t logNewestEntry = 0;

std::string fileNamePrefix;
size_t fileNamePrefixLenght = 0;

bool didIniAvailable = false;
bool didPrintResponse = true;
bool verboseLogging = false;
bool decodeJson = false;
bool decodeJsonOnly = false;

/// ==================================================================================================
///	LOCAL VARIABLES
/// ==================================================================================================

static const std::string unknown ("unknown");
static const std::string underscore ("_");

/**
 * Keep this currently hardcoded
 */
static const std::string iniFileName ("did-description.ini");

/**
 *
 */
static const std::string jsonFileName ("event_log_description.json");

/**
 * Default DID list used if no INI description file is available
 */
static const uint16_t fixedDidList[] = {0x1000U, 0x1001U, 0x1002U, 0x1003U, 0x1004U, 0x1100U,
										0x2003U, 0x2004U, 0x2005U, 0x2006U, 0x2007U, 0x2008U,
										0x2200U, 0x2201U, 0x2002U, 0x1504U, 0x2000U, 0x2001U,
										0x2010U, 0x2011U, 0x2012U, 0xF000U, 0xFF00U, 0xFF0FU};

/// ==================================================================================================
///	LOCAL FUNCTIONS
/// ==================================================================================================

static void nrc_callback (uint16_t nrc)
{
	// exit (nrc);
	sem_post (&cond1);
}

static void timeout_callback (void)
{
	sem_post (&cond1);
}

/**
 * Reading all DIDs refactored out from main function. It has a side effect by using
 * list of DIDs @link{didList}. Filled with IDs from INI description file
 * or initialized with array @link{fixedDidList} if this file is not available
 * @param didIniReader
 * @param didDecoder
 */
static void main_read_all_dids (DescriptionIniFileReader &didIniReader, DidDecoder &didDecoder)
{
	for (size_t i = 0; i < didList.size (); i++) {
		std::cout << "I = main, reading DID " << std::hex << didList[i] << std::dec << std::endl;

		didPrintResponse = !didIniReader.hasDescriptionForDid (didList[i]);
		srvReadDid.sendRequestForDid (didList[i], PRINT_RAW_DID);

		pthread_mutex_lock (&lock);
		// wait for configuration to be received
		sem_wait (&cond1);
		pthread_mutex_unlock (&lock);

		try {
			if (!PRINT_RAW_DID) {
				didDecoder.decodeAndPrintDid (didList[i], srvReadDid.getDidResponse ());
			}

			if (didList[i] == 0xFF00U) {
				// 		ENTRY(0xFF00U, main_flash_log_start, main_flash_log_end, DID_EMPTY)
				const DidResponse &response = srvReadDid.getDidResponse ();
				logAreaStart = (uint32_t)response.first.i32;
				logAreaEnd = (uint32_t)response.second.i32;
			}
			else if (didList[i] == 0xFF0FU) {
				//		ENTRY(0xFF0FU, nvm_event_oldestFlash, nvm_event_newestFlash, DID_EMPTY)
				const DidResponse &response = srvReadDid.getDidResponse ();
				logOldestEntry = (uint32_t)response.first.i32;
				logNewestEntry = (uint32_t)response.second.i32;
			}
			else {
				;
			}
		}
		catch (std::runtime_error &er) {
			std::cout << "E = main, std::runtime_error thrown while parsing response for DID 0x"
					  << std::hex << didList[i] << std::dec << ": " << er.what () << std::endl;
		}
	}
}

/// ==================================================================================================
/// GLOBAL FUNCTIONS
/// ==================================================================================================

/**
 *
 * @param result
 */
void routine_result_callback (RoutineControlResult result)
{
	std::cout << "I = routine_result_callback, routineId " << result.routineId
			  << ", subfunction: " << result.subfunction << ", resultCode: " << result.resultCode
			  << std::endl;

	sem_post (&cond1);
}

/**
 * Simply a main function
 * @param argc
 * @param argv
 * @return
 */
int main (int argc, char *argv[])
{
	std::string portName;
	BatchConfig batchConfig;

	// clang-format off
	TimeTools::initBoostTimezones();

	srvRunningConfig.setSerialContext(&s);
	srvGetVersion.setSerialContext(&s);
	srvEraseConfig.setSerialContext(&s);
	srvSendStartupConfig.setSerialContext(&s);
	srvReadDid.setSerialContext(&s);
	srvReadMemory.setSerialContext(&s);
	srvReset.setSerialContext(&s);
	srvRoutineControl.setSerialContext(&s);

	srvGetVersion.setConditionVariable(&cond1);
	srvRunningConfig.setConditionVariable(&cond1);
	srvEraseConfig.setConditionVariable(&cond1);
	srvReadDid.setConditionVariable(&cond1);
	srvReadMemory.setConditionVariable(&cond1);
	srvReset.setConditionVariable(&cond1);
	srvRoutineControl.setConditionVariable(&cond1);

	// put all handlers for diagnostics services into a callback map.
	// this map is later used by @link{SerialRxBackgroundWorker} to know
	// what to call on incoming diagnostic services response
	callbackMap.insert(std::pair<uint8_t, IService *>(KISS_RUNNING_CONFIG, &srvRunningConfig));
	callbackMap.insert(std::pair<uint8_t, IService *>(KISS_VERSION_AND_ID, &srvGetVersion));
	callbackMap.insert(std::pair<uint8_t, IService *>(KISS_ERASE_STARTUP_CFG_RESP, &srvEraseConfig));
	callbackMap.insert(std::pair<uint8_t, IService *>(KISS_PROGRAM_STARTUP_CFG_RESP, &srvSendStartupConfig));
	callbackMap.insert(std::pair<uint8_t, IService *>(KISS_READ_DID_RESP, &srvReadDid));
	callbackMap.insert(std::pair<uint8_t, IService *>(KISS_READ_MEM_ADDR_RESP, &srvReadMemory));
	callbackMap.insert(std::pair<uint8_t, IService *>(KISS_RESTART, &srvReset));
	callbackMap.insert(std::pair<uint8_t, IService *>(KISS_ROUTINE_CONTROL_RESP, &srvRoutineControl));

	bool breakEventsLogDumpOnCrcFail = false;
	bool showGui = false;

	SerialRxBackgroundWorker worker(&s, callbackMap, nrc_callback);
	worker.backgroundTimeoutCallback = timeout_callback;


	batchConfig.defaultBatch = true;

	// parsing all commandline arguments
	main_parse_commandline_args(argc, argv, &batchConfig, &portName, &breakEventsLogDumpOnCrcFail, &showGui, &decodeJson, &decodeJsonOnly);

	// creating an instance of wrapper class, which implements a specifics of each
	// diagnostics routine and exposes convinent api to use each of them, instead of "raw"
	// calls to Routine Control diagnostics service
	Routines routines(srvRoutineControl, srvReadDid);

	DescriptionIniFileReader didIniReader(iniFileName);
	didIniAvailable = didIniReader.parse();
	const std::map<uint16_t, DidDescription> &didDescription = didIniReader.getDescriptions();


	if (didIniAvailable) {
		std::cout << "I = main, DID description file created " << didIniReader.getCreationDate()
				<< ", having " << didDescription.size() << " definitions" << std::endl;

		std::cout << "I = main, DID description file header info: " << didIniReader.getHeaderDescription() <<  std::endl;

		didList = didIniReader.getDidList();
	}
	else {
		// if INI description file is not available create list from hardcoded array
		didList = std::vector<uint16_t>(std::begin(fixedDidList), std::end(fixedDidList));
	}

	// if no specific diagnostic service has been selected by commandline parameters
	// the tool will perform, so called "default batch"
	if (batchConfig.defaultBatch)
	{
		std::cout << std::endl<< "Default batch will be processed by this tool, which contains such steps:" << std::endl;
		std::cout << "\t1.Get software version." << std::endl;
		std::cout << "\t2.Get running config and store it in text and binary file." << std::endl;
		std::cout << "\t3.Read all DIDs, from a list in description INI file or hardcoded one if INI file is not available." << std::endl;
		std::cout << "\t4.Read complete event log and store it in text and binary file." << std::endl;
		std::cout << std::endl;
	}

	// reads JSON and creates database with event description (what parameters means etc)
	if (decodeJson || decodeJsonOnly) {
		// read content of a file from path 'jsonEventsFile'
		std::ifstream jsonFile (jsonFileName);
		if (!jsonFile.is_open ()) {
			std::cout << "E = Cannot open JSON events file: " << jsonFileName << std::endl;
			std::cout << "E = check if this file exists or do not use options --decode-json" << std::endl;
			return -5;
		}

		const std::string jsonContent ((std::istreambuf_iterator<char> (jsonFile)),
									   std::istreambuf_iterator<char> ());

		// create an instance of EventDescriptionsStorage on jsonEvents using data from file
		jsonEvents = std::make_unique<EventDescriptionsStorage> (jsonContent);
	}

	LogDumper logDumper(srvReadMemory, cond1, worker, std::move(jsonEvents), decodeJsonOnly);
	
	if(batchConfig.readDid && batchConfig.didToRead == "ALL")
	{
		std::cout << "I = main, no specific DID was specified, so all of them will be read" << std::endl;
	}

	bool portOpenResult = false;

	if (portName.length () > 1) {
		std::cout << "I = main, opening user specified port " << portName << std::endl;
		portOpenResult = s.init (portName, 9600);
	}
	else {
		std::string port = SerialPromptUserForPort::promptForSerial ();
		portOpenResult = s.init (port, 9600);
	}

	if (!portOpenResult) {
		std::cout << "E = main, cannot open and configure serial port. application cannot continue!"
				  << std::endl;
		return -1;
	}

	worker.start ();

	if (showGui)
	{
		static MainGui gui;
		gui.startGui();
		return 0;
	}

	// clang-format on
	// inverted logic to push default batch to the end
	if (batchConfig.monitorMode) {
		const int did = strtol (batchConfig.didToRead.c_str (), NULL, 16);
		didPrintResponse = !didIniReader.hasDescriptionForDid (did);

		main_make_filename_prefix (unknown, underscore, fileNamePrefix);
		DidDecoder didDecoder (didDescription, fileNamePrefix + ".did.log");

		while (true) {
			srvReadDid.sendRequestForDid (did, PRINT_RAW_DID);

			pthread_mutex_lock (&lock);
			// wait for configuration to be received
			sem_wait (&cond1);
			pthread_mutex_unlock (&lock);

			if (!PRINT_RAW_DID) {
				didDecoder.decodeAndPrintDid (did, srvReadDid.getDidResponse ());
				didDecoder.m_printDidNameDescription = false;
			}

			sleep (1);
		}
	}
	else if (!batchConfig.defaultBatch && !batchConfig.monitorMode) {
		main_make_filename_prefix (unknown, underscore, fileNamePrefix);
		DidDecoder didDecoder (didDescription, fileNamePrefix + ".did.log");

		// exec diagnostic services in order
		if (batchConfig.routineSetRtc) {
			routines.setRtcToLocalDateTime ();
		}
		if (batchConfig.readDid) {
			if (batchConfig.didToRead == "ALL") {
				main_read_all_dids (didIniReader, didDecoder);
			}
			else {
				const int did = strtol (batchConfig.didToRead.c_str (), NULL, 16);
				didPrintResponse = !didIniReader.hasDescriptionForDid (did);
				std::cout << "D = main, reading DID: 0x" << std::hex << did << std::endl;

				main_readDid (did, srvReadDid, s, lock, cond1, PRINT_RAW_DID);
				if (!PRINT_RAW_DID) {
					didDecoder.decodeAndPrintDid (did, srvReadDid.getDidResponse ());
				}
				std::cout << "D = main, did has been read" << std::endl;
			}
		}
		if (batchConfig.readConfig) {
			configManager =
				main_readConfig (srvGetVersion, srvRunningConfig, s, lock, cond1, fileNamePrefix);
		}
		if (batchConfig.writeConfig) {
			configManager = main_writeConfig (configManager,
											  srvGetVersion,
											  srvReadDid,
											  srvEraseConfig,
											  srvSendStartupConfig,
											  batchConfig,
											  s,
											  lock,
											  cond1);
		}
		if (batchConfig.amendConfig) {
			configManager = main_readConfig (srvGetVersion, srvRunningConfig, s, lock, cond1);

			ConfigImporter configImporter (configManager);

			const bool importResult = configImporter.importFromFile (batchConfig.configFileToWrite);
			if (!importResult) {
				throw std::runtime_error ("Configuration file malformed");
			}

			main_amendConfig (configManager,
							  srvReadDid,
							  srvEraseConfig,
							  srvSendStartupConfig,
							  s,
							  lock,
							  cond1);
		}
		if (batchConfig.performRestart) {
			srvReset.restart ();
		}
	}
	else {
		const std::string sw_version = main_getVersion (srvGetVersion, lock, cond1);

		srvRunningConfig.sendRequest ();

		pthread_mutex_lock (&lock);
		// wait for configuration to be received
		sem_wait (&cond1);
		pthread_mutex_unlock (&lock);

		std::string callsign;
		std::string apiName;

		configManager =
			SoftwareToConfigVersion::createConfigManager (srvRunningConfig.getConfigurationData (),
														  sw_version);
		//			std::make_shared<Ver0::ConfigurationManager>
		//(srvRunningConfig.getConfigurationData (), 													sw_version);

		IBasicConfig &basic = configManager->getBasicConfig ();
		IGsmConfig &gsm = configManager->getGsmConfig ();

		basic.getCallsign (callsign);
		gsm.getApiStationName (apiName);

		main_make_filename_prefix (callsign, apiName, fileNamePrefix);

		std::cout << "I = main, fileNamePrefix: " << fileNamePrefix << std::endl;

		srvRunningConfig.storeToBinaryFile (fileNamePrefix + ".conf.bin");
		ConfigExporter exporter (configManager);
		exporter.exportToFile (fileNamePrefix + ".conf");

		DidDecoder didDecoder (didDescription, fileNamePrefix + ".did.log");
		main_read_all_dids (didIniReader, didDecoder);

		std::cout << "I = main, logAreaStart at: 0x" << std::hex << logAreaStart
				  << ", logAreaEnd at: 0x" << logAreaEnd << std::endl;
		std::cout << "I = main, logOldestEntry at: 0x" << std::hex << logOldestEntry
				  << ", logNewestEntry at: 0x" << logNewestEntry << std::endl;

		logDumper.dumpEventsToReport (logAreaStart,
									  logAreaEnd,
									  fileNamePrefix + ".log",
									  breakEventsLogDumpOnCrcFail,
									  logOldestEntry,
									  logNewestEntry,
									  (size_t)0);
	}
	worker.terminate ();

	return 0;
}
