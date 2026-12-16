/*
 * ConfigExporter.cpp
 *
 * Implementation of INI configuration exporter
 */

#include "ConfigExporter.h"
#include <iomanip>
#include <iostream>

extern bool verboseLogging;

ConfigExporter::ConfigExporter (std::shared_ptr<IConfigurationManager> configManager)
	: configManager (configManager)
{
}

bool ConfigExporter::exportToFile (const std::string &filepath)
{
	try {
		iniContent.str ("");
		iniContent.clear ();

		// Generate INI content
		exportBasicConfig ();
		exportModeConfig ();
		exportSourceConfig ();
		exportUmbConfig ();
		exportRtuConfig ();
		exportGsmConfig ();

		// Write to file
		std::ofstream file (filepath);
		if (!file.is_open ()) {
			std::cerr << "Error: Cannot open file " << filepath << " for writing" << std::endl;
			return false;
		}

		std::cout << "I = ConfigExporter::exportToFile, " << filepath << std::endl;

		file << iniContent.str ();
		file.close ();

		if ((configManager->getConfigVersion () == 1) && verboseLogging) {
			ICompatConfig &compat = configManager->getCompatConfig ();

			std::cout << "D = ConfigExporter::exportToFile, getBasicBlockCompat: 0x" << std::hex
					  << compat.getBasicBlockCompat () << std::endl;
			std::cout << "D = ConfigExporter::exportToFile, getModeBlockCompat: 0x" << std::hex
					  << compat.getModeBlockCompat () << std::endl;
			std::cout << "D = ConfigExporter::exportToFile, getGsmBlockCompat: 0x" << std::hex
					  << compat.getGsmBlockCompat () << std::endl;
			std::cout << std::dec;
		}

		return true;
	}
	catch (const std::exception &e) {
		std::cerr << "Exception during export: " << e.what () << std::endl;
		return false;
	}
}

std::string ConfigExporter::exportToString ()
{
	iniContent.str ("");
	iniContent.clear ();

	exportBasicConfig ();
	exportModeConfig ();
	exportSourceConfig ();
	exportUmbConfig ();
	exportRtuConfig ();
	exportGsmConfig ();

	if ((configManager->getConfigVersion () == 1) && verboseLogging) {
		ICompatConfig &compat = configManager->getCompatConfig ();

		std::cout << "D = ConfigExporter::exportToString, getBasicBlockCompat: 0x" << std::hex
				  << compat.getBasicBlockCompat () << std::endl;
		std::cout << "D = ConfigExporter::exportToString, getModeBlockCompat: 0x" << std::hex
				  << compat.getModeBlockCompat () << std::endl;
		std::cout << "D = ConfigExporter::exportToString, getGsmBlockCompat: 0x" << std::hex
				  << compat.getGsmBlockCompat () << std::endl;
		std::cout << std::dec;
	}

	return iniContent.str ();
}

void ConfigExporter::exportBasicConfig ()
{
	try {
		IBasicConfig &basic = configManager->getBasicConfig ();
		addSection ("BasicConfig");

		std::string callsign;
		basic.getCallsign (callsign);
		addSetting ("callsign", callsign, "std::string");

		addSetting ("ssid", basic.getSsid (), "uint8_t");
		addSetting ("latitude", basic.getLatitude (), "float");

		{
			const uint8_t ns = basic.getNs ();
			if (ns == 'n' || ns == 'N') {
				const std::string n = "N";
				addSetting ("ns", n, "uint8_t");
			}
			else if (ns == 's' || ns == 'S') {
				const std::string s = "S";
				addSetting ("ns", s, "uint8_t");
			}
			else {
				std::cout
					<< "E = ConfigExporter::exportBasicConfig, unknown data for 'ns'!! value: "
					<< (int)ns << std::endl;
				addSetting ("ns", ns, "this value is wrong!");
			}
		}

		addSetting ("longitude", basic.getLongitude (), "float");

		{
			const uint8_t we = basic.getWe ();

			if (we == 'w' || we == 'W') {
				const std::string w = "W";
				addSetting ("we", w, "uint8_t");
			}
			else if (we == 'e' || we == 'E') {
				const std::string e = "E";
				addSetting ("we", e, "uint8_t");
			}
			else {
				std::cout
					<< "E = ConfigExporter::exportBasicConfig, unknown data for 'we'!! value: "
					<< (int)we << std::endl;
				addSetting ("we", we, "this value is wrong!");
			}
		}

		std::string comment;
		basic.getComment (comment);
		addSetting ("comment", comment, "std::string");

		addSetting ("symbol", basic.getSymbol (), "uint8_t");
		addSetting ("pathType", basic.getPathType (), "uint8_t");
		addSetting ("beaconBootup", basic.getBeaconBootup (), "bool");
		addSetting ("wxTransmitPeriod", basic.getWxTransmitPeriod (), "uint8_t");
		addSetting ("beaconTransmitPeriod", basic.getBeaconTransmitPeriod (), "uint8_t");
		addSetting ("wxDoubleTransmit", basic.getWxDoubleTransmit (), "uint8_t");
		addSetting ("batteryScalingA", basic.getBatteryScalingA (), " !! EXPERT !! ");
		addSetting ("batteryScalingB", basic.getBatteryScalingB (), " !! EXPERT !! ");
		addSettingButton ("buttonOneLeft", basic.getButtonOneLeft (), "button function");
		addSettingButton ("buttonTwoRight", basic.getButtonTwoRight (), "button function");
		// TODO: Currently this is not fully implemented in the controller, but the firmware
		// expect this to be set to something
		addSetting ("udsDiagSecurityAccess", 0xDEADBEEFu, "uint32_t");
		addSetting ("wxTransmitPeriodAggressivePwrsave",
					basic.getWxTransmitPeriodAggressivePwrsave (),
					"uint8_t");

		const uint8_t en1 = basic.getEngineering1 ();
		addSetting ("engineering1InhibitWxPowerHandler",
					(en1 & ENGINEERING1_INH_WX_PWR_HNDL) != 0,
					" !! EXPERT !! ");
		addSetting ("engineering1Rs485EarlyAssert",
					(en1 & ENGINEERING1_EARLY_TX_ASSERT) != 0,
					" !! EXPERT !! ");
		addSetting ("engineering1CycleGsmPowerOnNoComms",
					(en1 & ENGINEERING1_PWRCYCLE_GSM_ON_NOCOMM) != 0,
					" !! EXPERT !! ");

		const uint8_t en2 = basic.getEngineering2 ();
		addSetting ("engineering2RebootAfter24h",
					(en2 & ENGINEERING2_REBOOT_AFTER_24) != 0,
					" !! EXPERT !! ");
		addSetting ("engineering2PowerCycleRadioSupply",
					(en2 & ENGINEERING2_POWER_CYCLE_R) != 0,
					" !! EXPERT !! ");

		iniContent << "\n";
	}
	catch (const std::exception &e) {
		std::cerr << "Error exporting BasicConfig: " << e.what () << std::endl;
	}
}

void ConfigExporter::exportModeConfig ()
{
	try {
		IModeConfig &mode = configManager->getModeConfig ();
		addSection ("ModeConfig");

		addSetting ("digi", mode.getDigi (), "uint8_t");
		addSettingWx ("wx", mode.getWx (), "uint8_t");
		addSetting ("wxUmb", mode.getWxUmb (), "uint8_t");
		addSetting ("wxModbus", mode.getWxModbus (), "uint8_t");
		addSetting ("wxDavis", mode.getWxDavis (), "uint8_t");
		addSetting ("wxMs5611OrBme", mode.getWxMs5611OrBme (), "uint8_t");
		addSetting ("wxAnemometerConst", mode.getWxAnemometerConst (), "uint8_t");
		addSetting ("wxDustSensor", mode.getWxDustSensor (), "uint8_t");
		addSettingPt ("wxPtSensor", mode.getWxPtSensor (), "PT temperature sensor");
		addSetting ("victron", mode.getVictron (), "uint8_t");
		addSetting ("digiViscous", mode.getDigiViscous (), "uint8_t");
		addSetting ("digiOnlySsid", mode.getDigiOnlySsid (), "uint8_t");
		addSetting ("digiViscousDelay", mode.getDigiViscousDelay (), "uint8_t");
		addSetting ("digiDelay100msec", mode.getDigiDelay100msec (), "uint8_t");
		addSettingPowersave ("powersave", mode.getPowersave (), "uint8_t");
		addSetting ("powersaveKeepGsm", mode.getPowersaveKeepGsm (), "uint8_t");
		addSetting ("gsm", mode.getGsm (), "uint8_t");
		addSetting ("nvmLogger", mode.getNvmLogger (), "uint8_t");
		addSetting ("powersaveAggressiveScheduleStart",
					mode.getPowersaveAggressiveScheduleStart (),
					"uint8_t");
		addSetting ("powersaveAggressiveScheduleStop",
					mode.getPowersaveAggressiveScheduleStop (),
					"uint8_t");

		if (verboseLogging) {
			std::cout
				<< "D = ConfigExporter::exportModeConfig, configManager->getConfigVersion (): "
				<< (int)configManager->getConfigVersion () << std::endl;
		}

		if (configManager->getConfigVersion () == 1U) {
			// addSetting("")
			const uint8_t fanetRx = mode.getFanetReceive ();
			const uint8_t fanetTx = mode.getFanetTransmit ();

			if ((fanetRx & FANET_ENABLE) != 0 &&
				(fanetTx & (FANET_ENABLE | FANET_TRANSMIT_WEATHER)) ==
					(FANET_ENABLE | FANET_TRANSMIT_WEATHER)) {
				addSetting ("fanetTransmitWeather",
							true,
							"main switch enabling or disabling Skytraxx FANET weather frames");
			}
			else {
				addSetting ("fanetTransmitWeather",
							false,
							"main switch enabling or disabling Skytraxx FANET weather frames");
			}
		}

		iniContent << "\n";
	}
	catch (const std::exception &e) {
		std::cerr << "Error exporting ModeConfig: " << e.what () << std::endl;
	}
}

void ConfigExporter::exportSourceConfig ()
{
	try {
		ISourceConfig &source = configManager->getSourceConfig ();
		addSection ("SourceConfig");

		addSettingSource ("temperature",
						  SourceConfigForWhat::Temperature,
						  source.getTemperature (),
						  " INTERNAL or PT1000 or MODBUS or UMB or DAVIS_SERIAL_LOGGER");
		addSettingSource ("pressure",
						  SourceConfigForWhat::Pressure,
						  source.getPressure (),
						  " INTERNAL or MODBUS or UMB or DAVIS_SERIAL_LOGGER");
		addSettingSource ("humidity",
						  SourceConfigForWhat::Humidity,
						  source.getHumidity (),
						  " INTERNAL or MODBUS or UMB or DAVIS_SERIAL_LOGGER");
		addSettingSource ("wind",
						  SourceConfigForWhat::Wind,
						  source.getWind (),
						  " INTERNAL or MODBUS od MODBUS_FULL or UMB");

		iniContent << "\n";
	}
	catch (const std::exception &e) {
		std::cerr << "Error exporting SourceConfig: " << e.what () << std::endl;
	}
}

void ConfigExporter::exportUmbConfig ()
{
	try {
		IUmbConfig &umb = configManager->getUmbConfig ();
		addSection ("UmbConfig");

		addSetting ("slaveClass", umb.getSlaveClass (), "uint16_t");
		addSetting ("slaveId", umb.getSlaveId (), "uint16_t");
		addSetting ("channelWindSpeed", umb.getChannelWindSpeed (), "uint16_t");
		addSetting ("channelWindGust", umb.getChannelWindGust (), "uint16_t");
		addSetting ("channelWindDirection", umb.getChannelWindDirection (), "uint16_t");
		addSetting ("channelTemperature", umb.getChannelTemperature (), "uint16_t");
		addSetting ("channelQnh", umb.getChannelQnh (), "uint16_t");

		iniContent << "\n";
	}
	catch (const std::exception &e) {
		std::cerr << "Error exporting UmbConfig: " << e.what () << std::endl;
	}
}

void ConfigExporter::exportRtuConfig ()
{
	try {
		IRtuConfig &rtu = configManager->getRtuConfig ();
		addSection ("RtuConfig");

		addSetting ("slaveSpeed", rtu.getSlaveSpeed (), "uint16_t");
		addSetting ("slaveParity", rtu.getSlaveParity (), "uint8_t");
		addSetting ("slaveStopBits", rtu.getSlaveStopBits (), "uint8_t");
		addSetting ("useFullWindData", rtu.getUseFullWindData (), "uint8_t");
		addSetting ("temperatureSrc", rtu.getTemperatureSrc (), "uint8_t");
		addSetting ("humiditySrc", rtu.getHumiditySrc (), "uint8_t");
		addSetting ("pressureSrc", rtu.getPressureSrc (), "uint8_t");
		addSetting ("windDir", rtu.getWindDir (), "uint8_t");
		addSetting ("windSpeed", rtu.getWindSpeed (), "uint8_t");
		addSetting ("windGusts", rtu.getWindGusts (), "uint8_t");

		iniContent << "\n";

		exportRtuSlavesConfig ();
	}
	catch (const std::exception &e) {
		std::cerr << "Error exporting RtuConfig: " << e.what () << std::endl;
	}
}

void ConfigExporter::exportRtuSlavesConfig ()
{
	IRtuConfig &rtu = configManager->getRtuConfig ();

	const size_t howManySlaves = rtu.howManySlaves ();

	for (size_t i = 0; i < howManySlaves; i++) {
		const RtuSlave slave = rtu.getSlave (i);
		const std::string sectionName = "RtuSlave" + std::to_string (i);
		addSection (sectionName);

		addSetting ("busAddress", slave.busAddress, " ");
		addSetting ("function", slave.function, " ");
		addSetting ("readLen", slave.readLen, " ");
		addSetting ("registerAddress", slave.registerAddress, " ");
		addSetting ("scalingA", slave.scalingA, " ");
		addSetting ("scalingB", slave.scalingB, " ");
		addSetting ("scalingC", slave.scalingC, " ");
		addSetting ("scalingD", slave.scalingD, " ");
		addSetting ("signedValue", slave.signedValue, " ");
		iniContent << "\n";
	}
}

void ConfigExporter::exportGsmConfig ()
{
	try {
		IGsmConfig &gsm = configManager->getGsmConfig ();
		addSection ("GsmConfig");

		std::string pin, apn, username, password, apiUrl, stationName, server;
		uint32_t passcode;
		gsm.getPin (pin);
		gsm.getApn (apn);
		gsm.getUsername (username);
		gsm.getPassword (password);
		gsm.getApiBaseUrl (apiUrl);
		gsm.getApiStationName (stationName);
		gsm.getAprsisServer (server);
		gsm.getAprsisPpasscode (passcode);

		addSetting ("pin", pin, "std::string");
		addSetting ("apn", apn, "std::string");
		addSetting ("username", username, "std::string");
		addSetting ("password", password, "std::string");
		addSetting ("apiEnable", gsm.getApiEnable (), "uint8_t");
		addSetting ("apiBaseUrl", apiUrl, "std::string");
		addSetting ("apiStationName", stationName, "std::string");
		addSetting ("aprsisEnable", gsm.getAprsisEnable (), "uint8_t");
		addSetting ("aprsisServer", server, "std::string");
		addSetting ("aprsisPort", gsm.getAprsisPort (), "uint16_t");
		addSetting ("aprsisPasscode", passcode, "000000 - 999999");

		iniContent << "\n";
	}
	catch (const std::exception &e) {
		std::cerr << "Error exporting GsmConfig: " << e.what () << std::endl;
	}
}

void ConfigExporter::addSection (const std::string &sectionName)
{
	iniContent << "[" << sectionName << "]\n";
}

void ConfigExporter::addSetting (const std::string &key, uint8_t value,
								 const std::string &typeComment)
{
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettings:300, key: " << key
				  << ", value: " << static_cast<int> (value) << std::endl;
	}
	iniContent << key << " = " << static_cast<int> (value) << "\t\t# " << typeComment << "\n";
}

void ConfigExporter::addSetting (const std::string &key, uint16_t value,
								 const std::string &typeComment)
{
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettings:310, key: " << key << ", value: " << value
				  << std::endl;
	}
	iniContent << key << " = " << value << "\t\t# " << typeComment << "\n";
}

void ConfigExporter::addSetting (const std::string &key, uint32_t value,
								 const std::string &typeComment)
{
	// stored as hex, as this is used for bitmasks
	std::ostringstream oss;
	oss << "0x" << std::hex << std::uppercase << std::setw (8) << std::setfill ('0') << value;
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettings, key: " << key << ", value: " << oss.str ()
				  << std::endl;
	}
	iniContent << key << " = " << oss.str () << "\t\t# " << typeComment << "\n";
}

void ConfigExporter::addSetting (const std::string &key, float value,
								 const std::string &typeComment)
{
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettings:320, key: " << key
				  << ", value: " << formatFloat (value) << std::endl;
	}
	iniContent << key << " = " << formatFloat (value) << "\t\t# " << typeComment << "\n";
}

void ConfigExporter::addSetting (const std::string &key, bool value, const std::string &typeComment)
{
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettings:329, key: " << key
				  << ", value: " << (value ? "true" : "false") << std::endl;
	}
	iniContent << key << " = " << (value ? "true" : "false") << "\t\t# " << typeComment << "\n";
}

void ConfigExporter::addSetting (const std::string &key, const std::string &value,
								 const std::string &typeComment)
{
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettings:339, key: " << key
				  << ", value: " << escapeValue (value) << std::endl;
	}
	iniContent << key << " = " << escapeValue (value) << "\t\t# " << typeComment << "\n";
}

void ConfigExporter::addSettingPt (const std::string &key, uint8_t value,
								   const std::string &typeComment)
{
	BasicConfigPtSensor ptSensor (value);
	std::string convertedValue = ptSensor.toString ();
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettingPt, key: " << key << ", value: 0x" << std::hex
				  << (int)value << ", convertedValue: " << std::dec << convertedValue << std::endl;
	}
	iniContent << key << " = " << convertedValue << "\t\t# " << typeComment << "\n";
}

void ConfigExporter::addSettingSource (const std::string &key, SourceConfigForWhat what,
									   uint8_t value, const std::string &typeComment)
{
	SourceConfigSourceConfig source (value, what);
	std::string convertedValue = source.toString ();
	iniContent << key << " = " << convertedValue << "\t\t# " << typeComment << "\n";
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettingSource, key: " << key << ", value: 0x"
				  << std::hex << (int)value << ", convertedValue: " << std::dec << convertedValue
				  << std::endl;
	}
}

void ConfigExporter::addSettingPowersave (const std::string &key, uint8_t value,
										  const std::string &typeComment)
{
	ModeConfigPowersave powersave (value);
	std::string convertedValue = powersave.toString ();
	iniContent << key << " = " << convertedValue << "\t\t# " << typeComment << "\n";
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettingPowersave, key: " << key << ", value: 0x"
				  << std::hex << (int)value << ", convertedValue: " << std::dec << convertedValue
				  << std::endl;
	}
}

void ConfigExporter::addSettingButton (const std::string &key, BasicConfigButtonFunction value,
									   const std::string &typeComment)
{
	BasicConfigButton button (value);
	std::string convertedValue = button.toString ();
	iniContent << key << " = " << convertedValue << "\t\t# " << typeComment << "\n";
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettingButton, key: " << key << ", value: 0x"
				  << std::hex << (int)value << ", convertedValue: " << std::dec << convertedValue
				  << std::endl;
	}
}

void ConfigExporter::addSettingWx (const std::string &key, uint8_t value,
								   const std::string &typeComment)
{
	ModeConfigWx wx (value);
	std::string convertedValue = wx.toString ();
	iniContent << key << " = " << convertedValue << "\t\t# " << typeComment << "\n";
	if (verboseLogging) {
		std::cout << "---- ConfigExporter::addSettingWx, key: " << key << ", value: 0x" << std::hex
				  << (int)value << ", convertedValue: " << std::dec << convertedValue << std::endl;
	}
}

std::string ConfigExporter::escapeValue (const std::string &value)
{
	if (value.empty ()) {
		return "\"\"";
	}

	// Check if value needs quoting
	bool needsQuotes = false;
	for (char c : value) {
		if (c == ' ' || c == '=' || c == ';' || c == '#') {
			needsQuotes = true;
			break;
		}
	}

	if (needsQuotes) {
		std::string escaped = "\"";
		for (char c : value) {
			if (c == '\\' || c == '"') {
				escaped += '\\';
			}
			escaped += c;
		}
		escaped += "\"";
		return escaped;
	}

	return value;
}

std::string ConfigExporter::formatFloat (float value)
{
	std::ostringstream oss;
	oss << std::fixed << std::setprecision (6) << value;
	std::string result = oss.str ();

	// Remove trailing zeros
	size_t lastNonZero = result.find_last_not_of ('0');
	if (lastNonZero != std::string::npos && result[lastNonZero] != '.') {
		result = result.substr (0, lastNonZero + 1);
	}

	return result;
}
