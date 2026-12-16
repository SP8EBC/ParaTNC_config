/*
 * ConfigImporter.cpp
 *
 * Implementation of INI configuration importer
 */

#include "ConfigImporter.h"

#include <iterator>

extern bool verboseLogging;

#define CONFIG_IMPORTE_SET_FLAG(flag, bitpos) flag |= (1 << bitpos)

ConfigImporter::ConfigImporter (std::shared_ptr<IConfigurationManager> configManager)
	: configManager (configManager), currentSection (""), basicFlags (0), modeFlags (0),
	  sourceFlags (0), umbFlags (0), rtuFlags (0), gsmFlags (0), rtuSlavesCounter (0),
	  rtuSlaveFlags (0), enginnering1 (0), engineering2 (0)
{
	IBasicConfig &basic = configManager->getBasicConfig ();

	basic.setEngineering1 (0u);
	basic.setEngineering2 (0u);

	// flags for engineering1. it is completely optional option, defaults to zero
	CONFIG_IMPORTE_SET_FLAG (basicFlags, 13);
	CONFIG_IMPORTE_SET_FLAG (basicFlags, 14);

	basic.setBatteryScalingA (1010U);
	basic.setBatteryScalingB (110U);
	CONFIG_IMPORTE_SET_FLAG (basicFlags, 15); // battery scaling A
	CONFIG_IMPORTE_SET_FLAG (basicFlags, 16); // battery scaling B

	// these settings are optional. If any of those aren't set to valid geo latitude or
	// longitude, the controller will use values from "main" latitude and longitude
	// in basic section
	basic.setFanetLatitude (-555.55f);
	basic.setFanetLongitude (-555.55f);

	// fanet ID don't need to be explicitly configured. In such case it is automatically
	// generated from "ApiStationName" from GSM section
	basic.setFanetId (0xFFFFu);

	if (configManager->getConfigVersion () == 1) {
		configManager->calculateAndSetCompatibility ();
	}
}

bool ConfigImporter::importFromFile (const std::string &filepath)
{
	try {
		std::ifstream file (filepath);
		if (!file.is_open ()) {
			std::cerr << "Error: Cannot open file " << filepath << " for reading" << std::endl;
			return false;
		}

		std::stringstream buffer;
		buffer << file.rdbuf ();
		file.close ();

		return importFromString (buffer.str ());
	}
	catch (const std::exception &e) {
		std::cerr << "Exception during import: " << e.what () << std::endl;
		return false;
	}
}

bool ConfigImporter::importFromString (const std::string &content)
{
	try {
		currentSection = "";
		std::istringstream iss (content);
		std::string line;

		while (std::getline (iss, line)) {
			// Remove comments
			line = stripComment (line);
			// Trim whitespace
			line = trim (line);

			// Skip empty lines
			if (line.empty ()) {
				continue;
			}

			// Check if it's a section header
			if (line[0] == '[') {
				parseSection (line);
			}
			else {
				// Parse as setting
				parseSetting (line);
			}
		}

		if (verboseLogging && (configManager->getConfigVersion() == 1)) {
			ICompatConfig &compat = configManager->getCompatConfig ();

			std::cout << "D = ConfigImporter::importFromString, getBasicBlockCompat: 0x" << std::hex
					  << compat.getBasicBlockCompat () << std::endl;
			std::cout << "D = ConfigImporter::importFromString, getModeBlockCompat: 0x" << std::hex
					  << compat.getModeBlockCompat () << std::endl;
			std::cout << "D = ConfigImporter::importFromString, getGsmBlockCompat: 0x" << std::hex
					  << compat.getGsmBlockCompat () << std::endl;
			std::cout << std::dec;
		}

		return true;
	}
	catch (const std::exception &e) {
		std::cerr << "Exception during import: " << e.what () << std::endl;
		return false;
	}
}

bool ConfigImporter::allSet ()
{
	bool result = false;
	bool modeResult = false;

	const bool basicResult = checkFlags (basicFlags, 20);
	if (configManager->getConfigVersion () == 1) {
		modeResult = checkFlags (modeFlags, 20);

		// check if 'fanetTransmitWeather' is present in the configuration file,
		// what is mandatory in Configuration Scheme ver 1 - software version
		// FB00 and up
		if ((modeFlags & (1 << 20)) == 0U) {
			std::cout << "E = ConfigImporter::allSet, a mandatory option 'fanetTransmitWeather' is "
						 "not typed into the config file, this program will bail out shortly!"
					  << std::endl;
		}
	}
	else if (configManager->getConfigVersion () == 0) {
		modeResult = checkFlags (modeFlags, 19);
	}
	const bool sourceResult = checkFlags (sourceFlags, 3);
	const bool umbResult = checkFlags (umbFlags, 6);
	const bool rtuResult = checkFlags (rtuFlags, 9);
	const bool gsmResult = checkFlags (gsmFlags, 10);

	if (basicResult && modeResult && sourceResult && umbResult && rtuResult && gsmResult) {
		result = true;
	}
	else {
		std::cout << "E = ConfigImporter::allSet, missing configuration, modeResult: "
				  << (int)modeResult << ", basicResult: " << (int)basicResult
				  << ", sourceResult: " << (int)sourceResult << ", umbResult: " << (int)umbResult
				  << ", rtuResult: " << (int)rtuResult << ", gsmResult: " << (int)gsmResult
				  << std::endl;

		printMissingMandatoryOptions ();
	}

	return result;
}

unsigned ConfigImporter::printMissingMandatoryOptions ()
{
	// Names of options, indexed by a bit position in a corresponding *Flags member.
	// nullptr marks a bit which is not mandatory or set implicitly by the importer
	// itself (in the constructor or unconditionally in a section parser)
	static const char *const basicNames[] = {
		"callsign",							 // 0
		"ssid",								 // 1
		"latitude",							 // 2
		"ns",								 // 3
		"longitude",						 // 4
		"we",								 // 5
		"comment",							 // 6
		"symbol",							 // 7
		"pathType",							 // 8
		"beaconBootup",						 // 9
		"wxTransmitPeriod",					 // 10
		"beaconTransmitPeriod",				 // 11
		"wxDoubleTransmit",					 // 12
		nullptr,							 // 13 - engineering1, optional
		nullptr,							 // 14 - engineering2, optional
		nullptr,							 // 15 - batteryScalingA, optional
		nullptr,							 // 16 - batteryScalingB, optional
		"buttonOneLeft",					 // 17
		"buttonTwoRight",					 // 18
		nullptr,							 // 19 - udsDiagSecurityAccess, set implicitly
		"wxTransmitPeriodAggressivePwrsave", // 20
	};

	static const char *const modeNames[] = {
		"digi",								// 0
		"wx",								// 1
		"wxUmb",							// 2
		"wxModbus",							// 3
		"wxDavis",							// 4
		"wxMs5611OrBme",					// 5
		"wxAnemometerConst",				// 6
		"wxDustSensor",						// 7
		"wxPtSensor",						// 8
		"victron",							// 9
		"digiViscous",						// 10
		"digiOnlySsid",						// 11
		"digiViscousDelay",					// 12
		"digiDelay100msec",					// 13
		"powersave",						// 14
		"powersaveKeepGsm",					// 15
		"gsm",								// 16
		"nvmLogger",						// 17
		"powersaveAggressiveScheduleStart", // 18
		"powersaveAggressiveScheduleStop",	// 19
		"fanetTransmitWeather",				// 20 - config scheme ver 1 only
	};

	static const char *const sourceNames[] = {"temperature", "pressure", "humidity", "wind"};

	static const char *const umbNames[] = {"slaveClass",
										   "slaveId",
										   "channelWindSpeed",
										   "channelWindGust",
										   "channelWindDirection",
										   "channelTemperature",
										   "channelQnh"};

	static const char *const rtuNames[] = {"slaveSpeed",
										   "slaveParity",
										   "slaveStopBits",
										   "useFullWindData",
										   "temperatureSrc",
										   "humiditySrc",
										   "pressureSrc",
										   "windDir",
										   "windSpeed",
										   "windGusts"};

	static const char *const gsmNames[] = {"pin",
										   "apn",
										   "username",
										   "password",
										   "apiEnable",
										   "apiBaseUrl",
										   "apiStationName",
										   "aprsisEnable",
										   "aprsisServer",
										   "aprsisPort",
										   "aprsisPasscode"};

	unsigned missing = 0;

	// checks 'count' lowest bits of 'flags' and prints a name of every option not set
	auto checkSection =
		[&missing] (const char *section, uint64_t flags, const char *const *names, size_t count) {
			for (size_t i = 0; i < count; i++) {
				if (names[i] == nullptr) {
					continue;
				}
				if ((flags & (1ULL << i)) == 0U) {
					std::cout << "\t\tMissing option '" << names[i] << "' in section [" << section
							  << "]" << std::endl;
					missing++;
				}
			}
		};

	size_t modeCount = 0;
	if (configManager->getConfigVersion () == 1) {
		modeCount = 21; // bits 0 - 20, including fanetTransmitWeather
	}
	else if (configManager->getConfigVersion () == 0) {
		modeCount = 20; // bits 0 - 19
	}
	else {
		std::cout << "E = ConfigImporter::printMissingMandatoryOptions, unknown config version: "
				  << (int)configManager->getConfigVersion () << std::endl;
		throw std::out_of_range ("Unsupported configuration scheme version");
	}

	checkSection ("BasicConfig", basicFlags, basicNames, std::size (basicNames));
	checkSection ("ModeConfig", modeFlags, modeNames, modeCount);
	checkSection ("SourceConfig", sourceFlags, sourceNames, std::size (sourceNames));
	checkSection ("UmbConfig", umbFlags, umbNames, std::size (umbNames));
	checkSection ("RtuConfig", rtuFlags, rtuNames, std::size (rtuNames));
	checkSection ("GsmConfig", gsmFlags, gsmNames, std::size (gsmNames));

	if (missing != 0U) {
		std::cout << "\t\t" << missing << " mandatory option(s) missing in total" << std::endl;
	}

	return missing;
}

std::string ConfigImporter::toLowerCase (const std::string &str)
{
	std::string result = str;
	std::transform (result.begin (), result.end (), result.begin (), [] (unsigned char c) {
		return std::tolower (c);
	});
	return result;
}

std::string ConfigImporter::trim (const std::string &str)
{
	size_t start = str.find_first_not_of (" \t\r\n");
	if (start == std::string::npos)
		return "";

	size_t end = str.find_last_not_of (" \t\r\n");
	return str.substr (start, (end - start + 1));
}

std::string ConfigImporter::stripComment (const std::string &line)
{
	size_t semiPos = line.find (';');
	size_t hashPos = line.find ('#');

	size_t commentPos = std::string::npos;
	if (semiPos != std::string::npos && hashPos != std::string::npos) {
		commentPos = std::min (semiPos, hashPos);
	}
	else if (semiPos != std::string::npos) {
		commentPos = semiPos;
	}
	else if (hashPos != std::string::npos) {
		commentPos = hashPos;
	}

	if (commentPos != std::string::npos) {
		return line.substr (0, commentPos);
	}

	return line;
}

bool ConfigImporter::parseSection (const std::string &line)
{
	if (line[0] != '[' || line[line.length () - 1] != ']') {
		return false;
	}

	currentSection = line.substr (1, line.length () - 2);
	currentSection = toLowerCase (trim (currentSection));
	return true;
}

bool ConfigImporter::parseSetting (const std::string &line)
{
	size_t equalPos = line.find ('=');
	if (equalPos == std::string::npos) {
		return false;
	}

	std::string key = line.substr (0, equalPos);
	std::string value = line.substr (equalPos + 1);

	key = toLowerCase (trim (key));
	value = trim (value);

	if (currentSection == "basicconfig") {
		parseBasicConfigSetting (key, value);
	}
	else if (currentSection == "modeconfig") {
		parseModeConfigSetting (key, value);
	}
	else if (currentSection == "sourceconfig") {
		parseSourceConfigSetting (key, value);
	}
	else if (currentSection == "umbconfig") {
		parseUmbConfigSetting (key, value);
	}
	else if (currentSection == "rtuconfig") {
		parseRtuConfigSetting (key, value);
	}
	else if (currentSection == "gsmconfig") {
		parseGsmConfigSetting (key, value);
	}
	else {
		// rtu slave sections

		// checks if section name contains digits - currently only 6 slaves
		// are supported by ParaMETEO
		std::size_t found = currentSection.find_first_of ("012345");

		// digits have been found
		if (found != std::string::npos) {
			const std::string prefix = currentSection.substr (0, found);
			const int slaveId = atoi (currentSection.substr (found, 1).c_str ());
			if (prefix == "rtuslave") {
				parseRtuSlaveConfigSetting (slaveId, key, value);
			}
		}
	}

	return true;
}

void ConfigImporter::parseBasicConfigSetting (const std::string &key, const std::string &value)
{
	IBasicConfig &basic = configManager->getBasicConfig ();

	if (verboseLogging) {
		std::cout << "---- ConfigImporter::parseBasicConfigSetting, key: " << key
				  << ", value: " << value << std::endl;
	}

	if (key == "callsign") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 0);
		basic.setCallsign (parseString (value));
	}
	else if (key == "ssid") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 1);
		basic.setSsid (parseUint8 (value));
	}
	else if (key == "latitude") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 2);
		basic.setLatitude (parseFloat (value));
	}
	else if (key == "ns") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 3);
		const uint8_t ns = parseString (value)[0];
		if (ns == 'n' || ns == 'N') {
			const char n = 'N';
			basic.setNs ((uint8_t)n);
		}
		else if (ns == 's' || ns == 'S') {
			const char s = 'S';
			basic.setNs ((uint8_t)s);
		}
		else {
			std::cout << "E = ConfigImporter::parseBasicConfigSetting, value: " << value
					  << ", ns: " << (int)ns << std::endl;
			throw std::out_of_range ("Wrong value for 'ns' setting in [Basic] section");
		}
	}
	else if (key == "longitude") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 4);
		basic.setLongitude (parseFloat (value));
	}
	else if (key == "we") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 5);
		const uint8_t we = parseString (value)[0];
		if (we == 'w' || we == 'W' || we == 'e' || we == 'E') {
			basic.setWe (we);
		}
		else {
			std::cout << "E = ConfigImporter::parseBasicConfigSetting, value: " << value
					  << ", we: " << (int)we << std::endl;
			throw std::out_of_range ("Wrong value for 'we' setting in [Basic] section");
		}
	}
	else if (key == "comment") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 6);
		basic.setComment (parseString (value));
	}
	else if (key == "symbol") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 7);
		basic.setSymbol (parseUint8 (value));
	}
	else if (key == "pathtype") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 8);
		basic.setPathType (parseUint8 (value));
	}
	else if (key == "beaconbootup") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 9);
		basic.setBeaconBootup (parseBoolean (value));
	}
	else if (key == "wxtransmitperiod") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 10);
		basic.setWxTransmitPeriod (parseUint8 (value));
	}
	else if (key == "beacontransmitperiod") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 11);
		basic.setBeaconTransmitPeriod (parseUint8 (value));
	}
	else if (key == "wxdoubletransmit") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 12);
		basic.setWxDoubleTransmit (parseUint8 (value));
	}
	else if (key == "engineering1inhibitwxpowerhandler") { // ENGINEERING1_INH_WX_PWR_HNDL
		const uint8_t e1 = basic.getEngineering1 ();
		const bool enable = parseBoolean (value);
		if (enable) {
			basic.setEngineering1 (e1 | ENGINEERING1_INH_WX_PWR_HNDL);
		}
		else {
			basic.setEngineering1 (e1 & (0xFFu ^ ENGINEERING1_INH_WX_PWR_HNDL));
		}
		std::cout << "---- ConfigImporter::parseBasicConfigSetting, ENGINEERING1_INH_WX_PWR_HNDL, "
				  << "getEngineering1(): 0x" << std::hex << (int)basic.getEngineering1 ()
				  << std::dec << std::endl;
	}
	else if (key == "engineering1rs485earlyassert") { // ENGINEERING1_EARLY_TX_ASSERT
		const uint8_t e1 = basic.getEngineering1 ();
		const bool enable = parseBoolean (value);
		if (enable) {
			basic.setEngineering1 (e1 | ENGINEERING1_EARLY_TX_ASSERT);
		}
		else {
			basic.setEngineering1 (e1 & (0xFFu ^ ENGINEERING1_EARLY_TX_ASSERT));
		}
		std::cout << "---- ConfigImporter::parseBasicConfigSetting, ENGINEERING1_EARLY_TX_ASSERT, "
				  << "getEngineering1(): 0x" << std::hex << (int)basic.getEngineering1 ()
				  << std::dec << std::endl;
	}
	else if (key == "engineering1cyclegsmpoweronnocomms") { // ENGINEERING1_PWRCYCLE_GSM_ON_NOCOMM
		const uint8_t e1 = basic.getEngineering1 ();
		const bool enable = parseBoolean (value);
		if (enable) {
			basic.setEngineering1 (e1 | ENGINEERING1_PWRCYCLE_GSM_ON_NOCOMM);
		}
		else {
			basic.setEngineering1 (e1 & (0xFFu ^ ENGINEERING1_PWRCYCLE_GSM_ON_NOCOMM));
		}
		std::cout
			<< "---- ConfigImporter::parseBasicConfigSetting, ENGINEERING1_PWRCYCLE_GSM_ON_NOCOMM, "
			<< "getEngineering1(): 0x" << std::hex << (int)basic.getEngineering1 () << std::dec
			<< std::endl;
	}
	else if (key == "engineering2rebootafter24h") {
		const uint8_t e2 = basic.getEngineering2 ();
		const bool enable = parseBoolean (value);
		if (enable) {
			basic.setEngineering2 (e2 | ENGINEERING2_REBOOT_AFTER_24);
		}
		else {
			basic.setEngineering2 (e2 & (0xFFu ^ ENGINEERING2_REBOOT_AFTER_24));
		}
		std::cout << "---- ConfigImporter::parseBasicConfigSetting, ENGINEERING2_REBOOT_AFTER_24, "
				  << "getEngineering2(): 0x" << std::hex << (int)basic.getEngineering2 ()
				  << std::dec << std::endl;
	}
	else if (key == "engineering2powercycleradiosupply") {
		const uint8_t e2 = basic.getEngineering2 ();
		const bool enable = parseBoolean (value);
		if (enable) {
			basic.setEngineering2 (e2 | ENGINEERING2_POWER_CYCLE_R);
		}
		else {
			basic.setEngineering2 (e2 & (0xFFu ^ ENGINEERING2_POWER_CYCLE_R));
		}
		std::cout << "---- ConfigImporter::parseBasicConfigSetting, ENGINEERING2_POWER_CYCLE_R, "
				  << "getEngineering2(): 0x" << std::hex << (int)basic.getEngineering2 ()
				  << std::dec << std::endl;
	}
	else if (key == "batteryscalinga") {
		basic.setBatteryScalingA (parseUint16 (value));
	}
	else if (key == "batteryscalingb") {
		basic.setBatteryScalingB (parseUint16 (value));
	}
	else if (key == "buttononeleft") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 17);
		BasicConfigButton button (value);
		basic.setButtonOneLeft (button.function);
	}
	else if (key == "buttontworight") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 18);
		BasicConfigButton button (value);
		basic.setButtonTwoRight (button.function);
	}
	else if (key == "wxtransmitperiodaggressivepwrsave") {
		CONFIG_IMPORTE_SET_FLAG (basicFlags, 20);
		basic.setWxTransmitPeriodAggressivePwrsave (parseUint8 (value));
	}
	else if (key == "fanetlongitude" && (configManager->getConfigVersion () == 1u)) {
		// this option is not mandatory, refer to a comment in the constructor
		basic.setFanetLongitude (parseFloat (value));
	}
	else if (key == "fanetlatitude" && (configManager->getConfigVersion () == 1u)) {
		// this option is not mandatory, refer to a comment in the constructor
		basic.setFanetLatitude (parseFloat (value));
	}
	else if (key == "fanetid" && (configManager->getConfigVersion () == 1u)) {
		// this option is not mandatory, refer to a comment in the constructor
		basic.setFanetId (parseUint16 (value));
	}
	// else if (key == "udsdiagsecurityaccess") {
	//  TODO: Currently this is not fully implemented in the controller, but the firmware
	//  expect this to be set to something
	CONFIG_IMPORTE_SET_FLAG (basicFlags, 19);
	basic.setUdsDiagSecurityAccess (0xDEADBEEFu);
	//}
}

void ConfigImporter::parseModeConfigSetting (const std::string &key, const std::string &value)
{
	IModeConfig &mode = configManager->getModeConfig ();

	if (verboseLogging) {
		std::cout << "---- ConfigImporter::parseModeConfigSetting, key: " << key
				  << ", value: " << value << std::endl;
	}

	if (key == "digi") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 0);
		mode.setDigi (parseUint8 (value));
	}
	else if (key == "wx") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 1);
		ModeConfigWx wx (value);
		const uint8_t wxAsUint = wx.toUint8 ();
		mode.setWx (wxAsUint);
		if (verboseLogging) {
			std::cout << "---- ConfigImporter::parseModeConfigSetting, wx, value: " << value
					  << ", wxAsUint: 0x" << std::hex << (int)wxAsUint << std::endl;
		}
	}
	else if (key == "wxumb") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 2);
		mode.setWxUmb (parseUint8 (value));
	}
	else if (key == "wxmodbus") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 3);
		mode.setWxModbus (parseUint8 (value));
	}
	else if (key == "wxdavis") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 4);
		mode.setWxDavis (parseUint8 (value));
	}
	else if (key == "wxms5611orbme") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 5);
		mode.setWxMs5611OrBme (parseUint8 (value));
	}
	else if (key == "wxanemometerconst") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 6);
		mode.setWxAnemometerConst (parseUint8 (value));
	}
	else if (key == "wxdustsensor") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 7);
		mode.setWxDustSensor (parseUint8 (value));
	}
	else if (key == "wxptsensor") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 8);
		BasicConfigPtSensor ptSensor (value);
		const uint8_t ptSensorAsUint = ptSensor.toUint8 ();
		if (verboseLogging) {
			std::cout << "---- ConfigImporter::parseModeConfigSetting, ptSensor, value: " << value
					  << ", ptSensorAsUint: 0x" << std::hex << (int)ptSensorAsUint << std::endl;
		}
		mode.setWxPtSensor (ptSensorAsUint);
	}
	else if (key == "victron") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 9);
		mode.setVictron (parseUint8 (value));
	}
	else if (key == "digiviscous") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 10);
		mode.setDigiViscous (parseUint8 (value));
	}
	else if (key == "digionlyssid") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 11);
		mode.setDigiOnlySsid (parseUint8 (value));
	}
	else if (key == "digiviscousdelay") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 12);
		mode.setDigiViscousDelay (parseUint8 (value));
	}
	else if (key == "digidelay100msec") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 13);
		mode.setDigiDelay100msec (parseUint8 (value));
	}
	else if (key == "powersave") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 14);
		ModeConfigPowersave powersave (value);
		const uint8_t uint8 = powersave.toUint8 ();
		if (verboseLogging) {
			std::cout << "---- ConfigImporter::parseModeConfigSetting, powersave, value: " << value
					  << ", ptSensorAsUint: 0x" << std::hex << (int)uint8 << std::endl;
		}
		mode.setPowersave (uint8);
	}
	else if (key == "powersavekeepgsm") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 15);
		mode.setPowersaveKeepGsm (parseUint8 (value));
	}
	else if (key == "gsm") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 16);
		mode.setGsm (parseUint8 (value));
	}
	else if (key == "nvmlogger") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 17);
		mode.setNvmLogger (parseUint8 (value));
	}
	else if (key == "powersaveaggressiveschedulestart") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 18);
		mode.setPowersaveAggressiveScheduleStart (parseUint8 (value));
	}
	else if (key == "powersaveaggressiveschedulestop") {
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 19);
		mode.setPowersaveAggressiveScheduleStop (parseUint8 (value));
	}
	else if (key == "fanettransmitweather" && (configManager->getConfigVersion () == 1u)) {
		// fanetTransmitWeather = false		# main switch enabling or disabling Skytraxx FANET
		// weather frames
		CONFIG_IMPORTE_SET_FLAG (modeFlags, 20);
		bool en = parseBoolean (value);
		if (en) {
			mode.setFanetReceive (FANET_ENABLE);
			mode.setFanetTransmit (FANET_ENABLE | FANET_TRANSMIT_WEATHER);
		}
		else {
			mode.setFanetReceive (0u);
			mode.setFanetTransmit (0u);
		}
	}
}

void ConfigImporter::parseSourceConfigSetting (const std::string &key, const std::string &value)
{
	ISourceConfig &source = configManager->getSourceConfig ();

	uint8_t encodedValue = 0;

	if (key == "temperature") {
		CONFIG_IMPORTE_SET_FLAG (sourceFlags, 0);
		SourceConfigSourceConfig sourcecfg (value, SourceConfigForWhat::Temperature);
		source.setTemperature (sourcecfg.toUint8 ());
		encodedValue = sourcecfg.toUint8 ();
	}
	else if (key == "pressure") {
		CONFIG_IMPORTE_SET_FLAG (sourceFlags, 1);
		SourceConfigSourceConfig sourcecfg (value, SourceConfigForWhat::Pressure);
		source.setPressure (sourcecfg.toUint8 ());
		encodedValue = sourcecfg.toUint8 ();
	}
	else if (key == "humidity") {
		CONFIG_IMPORTE_SET_FLAG (sourceFlags, 2);
		SourceConfigSourceConfig sourcecfg (value, SourceConfigForWhat::Humidity);
		source.setHumidity (sourcecfg.toUint8 ());
		encodedValue = sourcecfg.toUint8 ();
	}
	else if (key == "wind") {
		CONFIG_IMPORTE_SET_FLAG (sourceFlags, 3);
		SourceConfigSourceConfig sourcecfg (value, SourceConfigForWhat::Wind);
		source.setWind (sourcecfg.toUint8 ());
		encodedValue = sourcecfg.toUint8 ();
	}

	if (verboseLogging) {
		std::cout << "---- ConfigImporter::parseSourceConfigSetting, key: " << key
				  << ", value: " << value << ", encodedValue: " << (int)encodedValue << std::endl;
	}
}

void ConfigImporter::parseUmbConfigSetting (const std::string &key, const std::string &value)
{
	IUmbConfig &umb = configManager->getUmbConfig ();

	if (verboseLogging) {
		std::cout << "---- ConfigImporter::parseUmbConfigSetting, key: " << key
				  << ", value: " << value << std::endl;
	}

	if (key == "slaveclass") {
		CONFIG_IMPORTE_SET_FLAG (umbFlags, 0);
		umb.setSlaveClass (parseUint16 (value));
	}
	else if (key == "slaveid") {
		CONFIG_IMPORTE_SET_FLAG (umbFlags, 1);
		umb.setSlaveId (parseUint16 (value));
	}
	else if (key == "channelwindspeed") {
		CONFIG_IMPORTE_SET_FLAG (umbFlags, 2);
		umb.setChannelWindSpeed (parseUint16 (value));
	}
	else if (key == "channelwindgust") {
		CONFIG_IMPORTE_SET_FLAG (umbFlags, 3);
		umb.setChannelWindGust (parseUint16 (value));
	}
	else if (key == "channelwinddirection") {
		CONFIG_IMPORTE_SET_FLAG (umbFlags, 4);
		umb.setChannelWindDirection (parseUint16 (value));
	}
	else if (key == "channeltemperature") {
		CONFIG_IMPORTE_SET_FLAG (umbFlags, 5);
		umb.setChannelTemperature (parseUint16 (value));
	}
	else if (key == "channelqnh") {
		CONFIG_IMPORTE_SET_FLAG (umbFlags, 6);
		umb.setChannelQnh (parseUint16 (value));
	}
}

void ConfigImporter::parseRtuConfigSetting (const std::string &key, const std::string &value)
{
	IRtuConfig &rtu = configManager->getRtuConfig ();

	if (verboseLogging) {
		std::cout << "---- ConfigImporter::parseRtuConfigSetting, key: " << key
				  << ", value: " << value << std::endl;
	}

	if (key == "slavespeed") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 0);
		rtu.setSlaveSpeed (parseUint16 (value));
	}
	else if (key == "slaveparity") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 1);
		rtu.setSlaveParity (parseUint8 (value));
	}
	else if (key == "slavestopbits") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 2);
		rtu.setSlaveStopBits (parseUint8 (value));
	}
	else if (key == "usefullwinddata") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 3);
		rtu.setUseFullWindData (parseUint8 (value));
	}
	else if (key == "temperaturesrc") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 4);
		rtu.setTemperatureSrc (parseUint8 (value));
	}
	else if (key == "humiditysrc") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 5);
		rtu.setHumiditySrc (parseUint8 (value));
	}
	else if (key == "pressuresrc") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 6);
		rtu.setPressureSrc (parseUint8 (value));
	}
	else if (key == "winddir") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 7);
		rtu.setWindDir (parseUint8 (value));
	}
	else if (key == "windspeed") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 8);
		rtu.setWindSpeed (parseUint8 (value));
	}
	else if (key == "windgusts") {
		CONFIG_IMPORTE_SET_FLAG (rtuFlags, 9);
		rtu.setWindGusts (parseUint8 (value));
	}
}

void ConfigImporter::parseRtuSlaveConfigSetting (uint8_t id, const std::string &key,
												 const std::string &value)
{
	IRtuConfig &rtu = configManager->getRtuConfig ();

	auto slave = rtu.getSlave (id);

	if (verboseLogging) {
		std::cout << "---- ConfigImporter::parseRtuSlaveConfigSetting, id: " << (int)id
				  << ", key: " << key << ", value: " << value << std::endl;
	}

	if (key == "busaddress") {
		slave.busAddress = (parseUint8 (value));
		rtuSlavesCounter++;
	}
	else if (key == "function") {
		slave.function = (parseUint8 (value));

		if ((slave.function != 0x03) && (slave.function != 0x04)) {
			std::cout << "E = ConfigImporter::parseRtuSlaveConfigSetting, id: " << (int)id
					  << ", potentially unsupported Modbus function!! " << std::endl;
		}
	}
	else if (key == "readlen") {
		slave.readLen = (parseUint16 (value));
	}
	else if (key == "registeraddress") {
		slave.registerAddress = (parseUint16 (value));
	}
	else if (key == "scalinga") {
		slave.scalingA = (parseUint8 (value));
	}
	else if (key == "scalingb") {
		slave.scalingB = (parseUint8 (value));
	}
	else if (key == "scalingc") {
		slave.scalingC = (parseUint8 (value));
	}
	else if (key == "scalingd") {
		slave.scalingD = (parseUint8 (value));
		if (slave.scalingD == 0) {
			throw std::out_of_range ("scalingD in Modbus-RTU slave config cannot equals zero, as "
									 "this will cause div/0 error");
		}
	}
	else if (key == "signedvalue") {
		slave.signedValue = (parseUint8 (value));
	}
	else {
		throw std::runtime_error ("unknown option in RTU slave config.");
	}

	rtu.setSlave (id, slave);

	/**
	 * 		addSetting("busAddress", slave.busAddress, " ");
			addSetting("function", slave.function, " ");
			addSetting("readLen", slave.readLen, " ");
			addSetting("registerAddress", slave.registerAddress, " ");
			addSetting("scalingA", slave.scalingA, " ");
			addSetting("scalingB", slave.scalingB, " ");
			addSetting("scalingC", slave.scalingC, " ");
			addSetting("scalingD", slave.scalingD, " ");
			addSetting("signedValue", slave.signedValue, " ");
	 *
	 */
}

void ConfigImporter::parseGsmConfigSetting (const std::string &key, const std::string &value)
{
	IGsmConfig &gsm = configManager->getGsmConfig ();

	if (verboseLogging) {
		std::cout << "---- ConfigImporter::parseGsmConfigSettin, key: " << key
				  << ", value: " << value << std::endl;
	}

	if (key == "pin") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 0);
		gsm.setPin (parseString (value));
	}
	else if (key == "apn") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 1);
		gsm.setApn (parseString (value));
	}
	else if (key == "username") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 2);
		gsm.setUsername (parseString (value));
	}
	else if (key == "password") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 3);
		gsm.setPassword (parseString (value));
	}
	else if (key == "apienable") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 4);
		gsm.setApiEnable (parseUint8 (value));
	}
	else if (key == "apibaseurl") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 5);
		gsm.setApiBaseUrl (parseString (value));
	}
	else if (key == "apistationname") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 6);
		gsm.setApiStationName (parseString (value));
	}
	else if (key == "aprsisenable") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 7);
		gsm.setAprsisEnable (parseUint8 (value));
	}
	else if (key == "aprsisserver") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 8);
		gsm.setAprsisServer (parseString (value));
	}
	else if (key == "aprsisport") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 9);
		gsm.setAprsisPort (parseUint16 (value));
	}
	else if (key == "aprsispasscode") {
		CONFIG_IMPORTE_SET_FLAG (gsmFlags, 10);
		gsm.setAprsisPpasscode (parseUint32 (value));
	}
}

uint8_t ConfigImporter::parseUint8 (const std::string &value)
{

	std::string lowercaseValue = toLowerCase (value);

	if (lowercaseValue == "true" || lowercaseValue == "yes" || lowercaseValue == "on") {
		std::cout << "W = ConfigImporter::parseUint8, '" << value
				  << "' explicitly converted to 1, when an integer was expected" << std::endl;
		return static_cast<uint8_t> (1);
	}
	else if (lowercaseValue == "false" || lowercaseValue == "no" || lowercaseValue == "off") {
		std::cout << "W = ConfigImporter::parseUint8, '" << value
				  << "' explicitly converted to 0, when an integer was expected" << std::endl;
		return static_cast<uint8_t> (0);
	}

	try {
		int val = std::stoi (value);
		return static_cast<uint8_t> (val & 0xFF);
	}
	catch (...) {
		return 0;
	}
}

uint16_t ConfigImporter::parseUint16 (const std::string &value)
{
	try {
		int val = std::stoi (value);
		return static_cast<uint16_t> (val & 0xFFFF);
	}
	catch (...) {
		return 0;
	}
}

uint32_t ConfigImporter::parseUint32 (const std::string &value)
{
	// base 0 accepts decimal, hex with 0x prefix and octal with 0 prefix
	size_t consumed = 0;
	unsigned long long val = 0;
	try {
		val = std::stoull (value, &consumed, 0);
	}
	catch (...) {
		std::cout << "E = ConfigImporter::parseUint32, cannot parse value: " << value << std::endl;
		throw std::out_of_range ("malformed input");
	}

	if (consumed != value.length ()) {
		std::cout << "E = ConfigImporter::parseUint32, trailing garbage in value: " << value
				  << std::endl;
		throw std::out_of_range ("malformed input");
	}
	else if (val > 0xFFFFFFFFULL) {
		std::cout << "E = ConfigImporter::parseUint32, value too big: " << value << std::endl;
		throw std::out_of_range ("malformed input");
	}
	else {
		return static_cast<uint32_t> (val);
	}
}

float ConfigImporter::parseFloat (const std::string &value)
{
	try {
		return std::stof (value);
	}
	catch (...) {
		return 0.0f;
	}
}

bool ConfigImporter::parseBoolean (const std::string &value)
{
	std::string lowercaseValue = toLowerCase (value);

	if (lowercaseValue == "true" || lowercaseValue == "1" || lowercaseValue == "yes" ||
		lowercaseValue == "on") {
		return true;
	}
	else if (lowercaseValue == "false" || lowercaseValue == "0" || lowercaseValue == "no" ||
			 lowercaseValue == "off") {
		return false;
	}
	else {
		throw std::runtime_error ("Error parsing boolean value from line: " + value);
	}
}

std::string ConfigImporter::parseString (const std::string &value)
{
	// Remove surrounding quotes if present
	std::string result = value;
	if (result.length () >= 2 && result[0] == '"' && result[result.length () - 1] == '"') {
		result = result.substr (1, result.length () - 2);
	}

	// Handle escaped characters
	std::string unescaped;
	for (size_t i = 0; i < result.length (); ++i) {
		if (result[i] == '\\' && i + 1 < result.length ()) {
			char nextChar = result[i + 1];
			if (nextChar == '\\' || nextChar == '"') {
				unescaped += nextChar;
				++i;
			}
			else {
				unescaped += result[i];
			}
		}
		else {
			unescaped += result[i];
		}
	}

	return unescaped;
}
