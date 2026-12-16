/*
 * ConfigVer1.h
 *
 *  Created on: Nov 18, 2025
 *      Author: mateusz
 */

#ifndef SHARED_CONFIG_CONFIGVER1_H_
#define SHARED_CONFIG_CONFIGVER1_H_

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "ConfigVer0_specific.h"
#include "IConfig.h"

namespace Ver1 {

// ============================================================================
// BASIC Configuration Decoder/Encoder
// ============================================================================
class BasicConfig : public IBasicConfig {
  protected:
	const std::vector<uint8_t> &configData;

	// Helper methods
	std::string readString (size_t offset, size_t maxLength) const;
	void writeString (size_t offset, size_t maxLength, const std::string &value);

	static BasicConfigButtonFunction toButtonFunction (uint8_t raw);

	template <typename T> T readValue (size_t offset) const
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		T value;
		std::memcpy (&value, &configData[offset], sizeof (T));
		return value;
	}

	template <typename T> void writeValue (size_t offset, T value)
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		std::memcpy (&const_cast<std::vector<uint8_t> &> (configData)[offset], &value, sizeof (T));
	}

  public:
	BasicConfig (const std::vector<uint8_t> &data);
	virtual ~BasicConfig () = default;

	// Decoder methods
	virtual void getCallsign (std::string &call) const;
	virtual std::string getCallsign () const;
	virtual uint8_t getSsid () const;
	virtual float getLatitude () const;
	virtual uint8_t getNs () const;
	virtual float getLongitude () const;
	virtual uint8_t getWe () const;
	virtual void getComment (std::string &comment) const;
	virtual std::string getComment () const;
	virtual uint8_t getSymbol () const;
	virtual uint8_t getPathType () const;
	virtual bool getBeaconBootup () const;
	virtual uint8_t getWxTransmitPeriod () const;
	virtual uint8_t getBeaconTransmitPeriod () const;
	virtual bool getWxDoubleTransmit () const;
	virtual uint8_t getEngineering1 () const;
	virtual uint8_t getEngineering2 () const;
	virtual uint16_t getBatteryScalingA () const;
	virtual uint16_t getBatteryScalingB () const;
	virtual BasicConfigButtonFunction getButtonOneLeft () const;
	virtual BasicConfigButtonFunction getButtonTwoRight () const;
	virtual uint32_t getUdsDiagSecurityAccess () const;
	virtual uint8_t getWxTransmitPeriodAggressivePwrsave () const;
	virtual float getFanetLongitude () const;
	virtual float getFanetLatitude () const;
	virtual uint16_t getFanetId () const;

	// Encoder methods
	virtual void setCallsign (const std::string &call);
	virtual void setSsid (uint8_t ssid);
	virtual void setLatitude (float latitude);
	virtual void setNs (uint8_t ns);
	virtual void setLongitude (float longitude);
	virtual void setWe (uint8_t we);
	virtual void setComment (const std::string &comment);
	virtual void setSymbol (uint8_t symbol);
	virtual void setPathType (uint8_t pathType);
	virtual void setBeaconBootup (bool bootup);
	virtual void setWxTransmitPeriod (uint8_t period);
	virtual void setBeaconTransmitPeriod (uint8_t period);
	virtual void setWxDoubleTransmit (bool doubleTransmit);
	virtual void setEngineering1 (uint8_t engineering);
	virtual void setEngineering2 (uint8_t engineering);
	virtual void setBatteryScalingA (uint16_t scaling);
	virtual void setBatteryScalingB (uint16_t scaling);
	virtual void setButtonOneLeft (BasicConfigButtonFunction function);
	virtual void setButtonTwoRight (BasicConfigButtonFunction function);
	virtual void setUdsDiagSecurityAccess (uint32_t access);
	virtual void setWxTransmitPeriodAggressivePwrsave (uint8_t period);
	virtual void setFanetLongitude (float lon);
	virtual void setFanetLatitude (float lat);
	virtual void setFanetId (uint16_t id);
};

// ============================================================================
// MODE Configuration Decoder/Encoder
// ============================================================================
class ModeConfig : public IModeConfig {
  protected:
	const std::vector<uint8_t> &configData;

	template <typename T> T readValue (size_t offset) const
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		T value;
		std::memcpy (&value, &configData[offset], sizeof (T));
		return value;
	}

	template <typename T> void writeValue (size_t offset, T value)
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		std::memcpy (&const_cast<std::vector<uint8_t> &> (configData)[offset], &value, sizeof (T));
	}

  public:
	ModeConfig (const std::vector<uint8_t> &data);
	virtual ~ModeConfig () = default;

	virtual uint8_t getDigi () const;
	virtual uint8_t getWx () const;
	virtual bool getWxUmb () const;
	virtual bool getWxModbus () const;
	virtual bool getWxDavis () const;
	virtual bool getWxMs5611OrBme () const;
	virtual uint8_t getWxAnemometerConst () const;
	virtual uint8_t getWxDustSensor () const;
	virtual uint8_t getWxPtSensor () const;
	virtual bool getVictron () const;
	virtual bool getDigiViscous () const;
	virtual bool getDigiOnlySsid () const;
	virtual uint8_t getDigiViscousDelay () const;
	virtual uint8_t getDigiDelay100msec () const;
	virtual uint8_t getPowersave () const;
	virtual bool getPowersaveKeepGsm () const;
	virtual bool getGsm () const;
	virtual uint8_t getNvmLogger () const;
	virtual uint8_t getPowersaveAggressiveScheduleStart () const;
	virtual uint8_t getPowersaveAggressiveScheduleStop () const;
	virtual uint8_t getFanetTransmit () const;
	virtual uint8_t getFanetReceive () const;

	virtual void setDigi (uint8_t digi);
	virtual void setWx (uint8_t wx);
	virtual void setWxUmb (bool wxUmb);
	virtual void setWxModbus (bool wxModbus);
	virtual void setWxDavis (bool wxDavis);
	virtual void setWxMs5611OrBme (bool sensor);
	virtual void setWxAnemometerConst (uint8_t anemometer);
	virtual void setWxDustSensor (uint8_t dust);
	virtual void setWxPtSensor (uint8_t ptSensor);
	virtual void setVictron (bool victron);
	virtual void setDigiViscous (bool viscous);
	virtual void setDigiOnlySsid (bool onlySsid);
	virtual void setDigiViscousDelay (uint8_t delay);
	virtual void setDigiDelay100msec (uint8_t delay);
	virtual void setPowersave (uint8_t powersave);
	virtual void setPowersaveKeepGsm (bool keepGsm);
	virtual void setGsm (bool gsm);
	virtual void setNvmLogger (uint8_t nvmLogger);
	virtual void setPowersaveAggressiveScheduleStart (uint8_t hour);
	virtual void setPowersaveAggressiveScheduleStop (uint8_t hour);
	virtual void setFanetTransmit (uint8_t txConfig);
	virtual void setFanetReceive (uint8_t rxConfig);
};

// ============================================================================
// SOURCE Configuration Decoder/Encoder
// ============================================================================
class SourceConfig : public ISourceConfig {
  protected:
	const std::vector<uint8_t> &configData;

	template <typename T> T readValue (size_t offset) const
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		T value;
		std::memcpy (&value, &configData[offset], sizeof (T));
		return value;
	}

	template <typename T> void writeValue (size_t offset, T value)
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		std::memcpy (&const_cast<std::vector<uint8_t> &> (configData)[offset], &value, sizeof (T));
	}

  public:
	SourceConfig (const std::vector<uint8_t> &data);
	virtual ~SourceConfig () = default;

	virtual uint8_t getTemperature () const;
	virtual uint8_t getPressure () const;
	virtual uint8_t getHumidity () const;
	virtual uint8_t getWind () const;

	virtual void setTemperature (uint8_t temp);
	virtual void setPressure (uint8_t pressure);
	virtual void setHumidity (uint8_t humidity);
	virtual void setWind (uint8_t wind);
};

// ============================================================================
// UMB Configuration Decoder/Encoder
// ============================================================================
class UmbConfig : public IUmbConfig {
  protected:
	const std::vector<uint8_t> &configData;

	template <typename T> T readValue (size_t offset) const
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		T value;
		std::memcpy (&value, &configData[offset], sizeof (T));
		return value;
	}

	template <typename T> void writeValue (size_t offset, T value)
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		std::memcpy (&const_cast<std::vector<uint8_t> &> (configData)[offset], &value, sizeof (T));
	}

  public:
	UmbConfig (const std::vector<uint8_t> &data);
	virtual ~UmbConfig () = default;

	virtual uint16_t getSlaveClass () const;
	virtual uint16_t getSlaveId () const;
	virtual uint16_t getChannelWindSpeed () const;
	virtual uint16_t getChannelWindGust () const;
	virtual uint16_t getChannelWindDirection () const;
	virtual uint16_t getChannelTemperature () const;
	virtual uint16_t getChannelQnh () const;

	virtual void setSlaveClass (uint16_t slaveClass);
	virtual void setSlaveId (uint16_t slaveId);
	virtual void setChannelWindSpeed (uint16_t channel);
	virtual void setChannelWindGust (uint16_t channel);
	virtual void setChannelWindDirection (uint16_t channel);
	virtual void setChannelTemperature (uint16_t channel);
	virtual void setChannelQnh (uint16_t channel);
};

// ============================================================================
// RTU Configuration Decoder/Encoder
// ============================================================================
class RtuConfig : public IRtuConfig {
  protected:
	const std::vector<uint8_t> &configData;

	template <typename T> T readValue (size_t offset) const
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		T value;
		std::memcpy (&value, &configData[offset], sizeof (T));
		return value;
	}

	template <typename T> void writeValue (size_t offset, T value)
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		std::memcpy (&const_cast<std::vector<uint8_t> &> (configData)[offset], &value, sizeof (T));
	}

  public:
	RtuConfig (const std::vector<uint8_t> &data);
	virtual ~RtuConfig () = default;

	virtual uint16_t getSlaveSpeed () const;
	virtual uint8_t getSlaveParity () const;
	virtual uint8_t getSlaveStopBits () const;
	virtual uint8_t getUseFullWindData () const;
	virtual uint8_t getTemperatureSrc () const;
	virtual uint8_t getHumiditySrc () const;
	virtual uint8_t getPressureSrc () const;
	virtual uint8_t getWindDir () const;
	virtual uint8_t getWindSpeed () const;
	virtual uint8_t getWindGusts () const;
	virtual RtuSlave getSlave (uint8_t id) const override;

	virtual void setSlaveSpeed (uint16_t speed);
	virtual void setSlaveParity (uint8_t parity);
	virtual void setSlaveStopBits (uint8_t stopBits);
	virtual void setUseFullWindData (uint8_t useFullWind);
	virtual void setTemperatureSrc (uint8_t tempSrc);
	virtual void setHumiditySrc (uint8_t humiditySrc);
	virtual void setPressureSrc (uint8_t pressureSrc);
	virtual void setWindDir (uint8_t windDir);
	virtual void setWindSpeed (uint8_t windSpeed);
	virtual void setWindGusts (uint8_t windGusts);
	virtual void setSlave (uint8_t id, RtuSlave &data) override;
	virtual size_t howManySlaves () const;
};

// ============================================================================
// GSM Configuration Decoder/Encoder
// ============================================================================
class GsmConfig : public IGsmConfig {
  protected:
	const std::vector<uint8_t> &configData;

	std::string readString (size_t offset, size_t maxLength) const;
	void writeString (size_t offset, size_t maxLength, const std::string &value);

	template <typename T> T readValue (size_t offset) const
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		T value;
		std::memcpy (&value, &configData[offset], sizeof (T));
		return value;
	}

	template <typename T> void writeValue (size_t offset, T value)
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		std::memcpy (&const_cast<std::vector<uint8_t> &> (configData)[offset], &value, sizeof (T));
	}

  public:
	GsmConfig (const std::vector<uint8_t> &data);
	virtual ~GsmConfig () = default;

	virtual void getPin (std::string &pin) const;
	virtual std::string getPin () const;
	virtual void getApn (std::string &apn) const;
	virtual std::string getApn () const;
	virtual void getUsername (std::string &username) const;
	virtual std::string getUsername () const;
	virtual void getPassword (std::string &password) const;
	virtual std::string getPassword () const;
	virtual uint8_t getApiEnable () const;
	virtual void getApiBaseUrl (std::string &url) const;
	virtual std::string getApiBaseUrl () const;
	virtual void getApiStationName (std::string &stationName) const;
	virtual std::string getApiStationName () const;
	virtual uint8_t getAprsisEnable () const;
	virtual void getAprsisServer (std::string &server) const;
	virtual std::string getAprsisServer () const;
	virtual uint16_t getAprsisPort () const;
	virtual void getAprsisPpasscode (uint32_t &passcode) const;
	virtual uint32_t getAprsisPpasscode () const;

	virtual void setPin (const std::string &pin);
	virtual void setApn (const std::string &apn);
	virtual void setUsername (const std::string &username);
	virtual void setPassword (const std::string &password);
	virtual void setApiEnable (uint8_t apiEnable);
	virtual void setApiBaseUrl (const std::string &url);
	virtual void setApiStationName (const std::string &stationName);
	virtual void setAprsisEnable (uint8_t aprsisEnable);
	virtual void setAprsisServer (const std::string &server);
	virtual void setAprsisPort (uint16_t port);
	virtual void setAprsisPpasscode (const uint32_t passcode);
};

// ============================================================================
// COMPAT Decoder/Encoder
// ============================================================================
class CompatConfig : public ICompatConfig {
  protected:
	const std::vector<uint8_t> &configData;

	template <typename T> T readValue (size_t offset) const
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		T value;
		std::memcpy (&value, &configData[offset], sizeof (T));
		return value;
	}

	template <typename T> void writeValue (size_t offset, T value)
	{
		if (offset + sizeof (T) > configData.size ()) {
			throw std::out_of_range ("Config data access out of bounds");
		}
		std::memcpy (&const_cast<std::vector<uint8_t> &> (configData)[offset], &value, sizeof (T));
	}

  public:
	CompatConfig (const std::vector<uint8_t> &data);
	virtual ~CompatConfig () = default;

	virtual uint64_t getGsmBlockCompat () override;
	virtual void setModeBlockCompat (uint64_t val) override;
	virtual void setSourcesBlockCompat (uint64_t val) override;
	virtual uint64_t getBasicBlockCompat () override;
	virtual void setGsmBlockCompat (uint64_t val) override;
	virtual uint64_t getModeBlockCompat () override;
	virtual void setRtuBLockCompat (uint64_t val) override;
	virtual uint64_t getUmbBlockCompat () override;
	virtual void setUmbBlockCompat (uint64_t val) override;
	virtual uint64_t getSourcesBlockCompat () override;
	virtual void setBasicBlockCompat (uint64_t val) override;
	virtual uint64_t getRtuBlockCompat () override;
};

// ============================================================================
// Main Configuration Manager
// ============================================================================
class ConfigurationManager : public IConfigurationManager {
  private:
	std::vector<uint8_t> configData;
	BasicConfig basicConfig;
	ModeConfig modeConfig;
	SourceConfig sourceConfig;
	UmbConfig umbConfig;
	RtuConfig rtuConfig;
	GsmConfig gsmConfig;
	CompatConfig compatConfig;

  public:
	ConfigurationManager (const std::vector<uint8_t> &data, const std::string &swVersion)
		: configData (data), basicConfig (configData), modeConfig (configData),
		  sourceConfig (configData), umbConfig (configData), rtuConfig (configData),
		  gsmConfig (configData), compatConfig (configData)
	{
		std::cout << "I = Ver1::ConfigurationManager" << std::endl;
	}

	ConfigurationManager ();

	virtual IBasicConfig &getBasicConfig () { return basicConfig; }
	virtual IModeConfig &getModeConfig () { return modeConfig; }
	virtual ISourceConfig &getSourceConfig () { return sourceConfig; }
	virtual IUmbConfig &getUmbConfig () { return umbConfig; }
	virtual IRtuConfig &getRtuConfig () { return rtuConfig; }
	virtual IGsmConfig &getGsmConfig () { return gsmConfig; }
	virtual ICompatConfig &getCompatConfig () { return compatConfig; }

	virtual uint32_t getConfigCounter ();
	virtual void setConfigCounter (uint32_t value);

	virtual void calculateAndSetCompatibility ();

	virtual uint32_t calculateAndSetChecksum ();

	const std::vector<uint8_t> &getConfigData () const { return configData; }

	virtual void print (PrintVerbosity verbosity);

	virtual uint8_t getConfigVersion ();
};

} // namespace Ver1

#endif /* SHARED_CONFIG_CONFIGVER1_H_ */
