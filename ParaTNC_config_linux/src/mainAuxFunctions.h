/*
 * mainAuxFunctions.h
 *
 *  Created on: Dec 27, 2025
 *      Author: mateusz
 */

#ifndef SRC_MAINAUXFUNCTIONS_H_
#define SRC_MAINAUXFUNCTIONS_H_

#include "../shared/services/SrvEraseStartupConfig.h"
#include "../shared/services/SrvGetRunningConfig.h"
#include "../shared/services/SrvGetVersionAndId.h"
#include "../shared/services/SrvReadDid.h"
#include "../shared/services/SrvSendStartupConfig.h"

#include <memory>

#include "BatchConfig_t.h"

/**
 * Generates a prefix for files created from data received from the controller
 * @param callsign decoded from configuration blob
 * @param api_name decoded from configuration blob
 * @param out output string the prefix will be assembled into
 * @return length of prefix
 */
size_t main_make_filename_prefix (std::string &callsign, std::string &api_name, char *out,
								  size_t max_out_ln);

/**
 *
 * @param callsign
 * @param api_name
 * @param out
 * @return
 */
size_t main_make_filename_prefix (const std::string &callsign, const std::string &api_name,
								  std::string &out);

/**
 *
 * @param srvGetVersion reference to instance of a service
 * @param lock reference to a mutex which guards against concurrent access to condition variable
 * @param cond1 reference to a semaphore, which block caller until the did is read
 * @return
 */
std::string main_getVersion (SrvGetVersionAndId &srvGetVersion, pthread_mutex_t &lock,
							 sem_t &cond1);

/**
 * Reads a did from connected controller
 * @param did numer to read from range 0x0000u to 0xFFFFu
 * @param _srvReadDid reference to an instance of ReadDID service handler
 * @param _s reference to serial port wrapper
 * @param _lock reference to a mutex which guards against concurrent access to condition variable
 * @param _cond1 reference to a semaphore, which block caller until the did is read
 */
void main_readDid (const int did, SrvReadDid &_srvReadDid, Serial &_s, pthread_mutex_t &_lock,
				   sem_t &_cond1, bool _printReponse);

/**
 *
 * @param _srvRunningConfig
 * @param _s
 * @param _lock
 * @param _cond1
 * @return
 */
std::shared_ptr<IConfigurationManager> main_readConfig (SrvGetVersionAndId &_srvGetVersion,
														SrvGetRunningConfig &_srvRunningConfig,
														Serial &_s, pthread_mutex_t &_lock,
														sem_t &_cond1);

/**
 *
 * @param _srvRunningConfig
 * @param _s
 * @param _lock
 * @param _cond1
 * @param _fileNamePrefix
 * @return
 */
std::shared_ptr<IConfigurationManager> main_readConfig (SrvGetVersionAndId &_srvGetVersion,
														SrvGetRunningConfig &_srvRunningConfig,
														Serial &_s, pthread_mutex_t &_lock,
														sem_t &_cond1, std::string _fileNamePrefix);

/**
 *
 * @param _configManager
 * @param _srvReadDid
 * @param _srvEraseConfig
 * @param _srvSendStartupConfig
 * @param _batchConfig
 * @param _s
 * @param _lock
 * @param _cond1
 * @return
 */
std::shared_ptr<IConfigurationManager>
main_writeConfig (std::shared_ptr<IConfigurationManager> _configManager,
				  SrvGetVersionAndId &_srvGetVersion, SrvReadDid &_srvReadDid,
				  SrvEraseStartupConfig &_srvEraseConfig,
				  SrvSendStartupConfig &_srvSendStartupConfig, BatchConfig &_batchConfig,
				  Serial &_s, pthread_mutex_t &_lock, sem_t &_cond1);

/**
 *
 * @param _configManager
 * @param _srvReadDid
 * @param _srvEraseConfig
 * @param _srvSendStartupConfig
 * @param _s
 * @param _lock
 * @param _cond1
 * @return
 */
void main_amendConfig (std::shared_ptr<IConfigurationManager> _configManager,
					   SrvGetVersionAndId &_srvGetVersion, SrvReadDid &_srvReadDid,
					   SrvEraseStartupConfig &_srvEraseConfig,
					   SrvSendStartupConfig &_srvSendStartupConfig, Serial &_s,
					   pthread_mutex_t &_lock, sem_t &_cond1);

/**
 *
 * @param argc
 * @param argv
 * @param batchConfig
 * @param portName
 * @param breakEventsLogDumpOnCrcFail
 */
void main_parse_commandline_args (int argc, char *argv[], BatchConfig *batchConfig,
								  std::string *portName, bool *breakEventsLogDumpOnCrcFail,
								  bool *showGui, bool *decodeJson, bool *decodeJsonOnly);

#endif /* SRC_MAINAUXFUNCTIONS_H_ */
