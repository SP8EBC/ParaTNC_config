/*
 * Ver1Map.h
 *
 * 	Configuration data map for FB00
 *
 *  Created on: Dec 06, 2026
 *      Author: mateusz
 */

#ifndef SRC_CONFIG_VER1MAP_H_
#define SRC_CONFIG_VER1MAP_H_


#define VER1_CONFIG_MODE_PGM_CNTR	0x0
#define VER1_CONFIG_MODE_OFSET		0x20			//	Current size: 0x18, free: 0x8
#define VER1_CONFIG_BASIC_OFFSET		0x40			//	Current size: 0xB8, free: 0x28
#define VER1_CONFIG_SOURCES_OFFSET	0x120			//	Current size: 0x8,  free: 0x18
#define VER1_CONFIG_UMB_OFFSET		0x140			//	Current size: 0x10, free: 0x10
#define VER1_CONFIG_RTU_OFFSET		0x160			//	Current size: 0x54, free: 0x4C
#define VER1_CONFIG_GSM_OFFSET		0x200			//	Current size: 0x114 - FIXME: overruns VER1_CONFIG__END__OFFSET
#define VER1_CONFIG_COMPAT_OFFSET	0x790
#define VER1_CONFIG_BLOCK_SIZE		0x800

#define VER1_CRC_OFFSET				0x7F8
#define VER1_CRC_16B_WORD_OFFSET		VER1_CRC_OFFSET / 2
#define VER1_CRC_32B_WORD_OFFSET		VER1_CRC_OFFSET / 4

#define VER1_BASIC_CALLSIGN_OFFSET			0x0			// string - max ln 7
#define VER1_BASIC_SSID_OFFSET				0x7			// uint8_t
#define VER1_BASIC_LATITUDE_OFFSET			0x8			// float32_t
#define VER1_BASIC_NS_OFFSET					0xC			// uint8_t
#define VER1_BASIC_LONGITUDE_OFFS			0x10		// float32_t
#define VER1_BASIC_WE_OFFSET					0x14		// uint8_t
#define VER1_BASIC_COMMENT_OFFSET			0x15		// string - max ln 128
	#define VER1_BASIC_COMMENT_LENGHT		128
#define VER1_BASIC_SYMBOL_OFFSET				0x95		// uint8_t
#define VER1_BASIC_PATHTYPE_OFFSET			0x96		// uint8_t
#define VER1_BASIC_BEACON_BOOTUP_OFFSET		0x97		// uint8_t
#define VER1_BASIC_WX_TRANSMIT_PERIOD		0x98		// uint8_t
#define VER1_BASIC_BEACON_TRANSMIT_PERIOD	0x99		// uint8_t
#define VER1_BASIC_WX_DOUBLE_TRANSMIT		0x9A		// uint8_t
#define VER1_BASIC_WX_ENGINEERING_1			0x9B		// uint8_t
#define VER1_BASIC_WX_ENGINEERING_2			0x9C		// uint8_t
#define VER1_BASIC_BATTERY_SCALING_A			0x9E		// uint16_t
#define VER1_BASIC_BATTERY_SCALING_B			0xA0		// uint16_t
#define VER1_BASIC_BUTTON_ONE_LEFT			0xA2		// uint8_t
#define VER1_BASIC_BUTTON_TWO_RIGHT			0xA3		// uint8_t
#define VER1_BASIC_UDS_DIAG_SEC_ACCESS		0xA4		// uint32_t
#define VER1_BASIC_WX_TRANSMIT_PERIOD_AGGRESSIVE_PSAVE	0xA8	// uint8_t
#define VER1_BASIC_FANET_LONGITUDE_OFFSET	0xAC		// float32_t
#define VER1_BASIC_FANET_LATITUDE_OFFSET		0xB0		// float32_t
#define VER1_BASIC_FANET_ID_OFFSET			0xB4		// uint16_t

#define VER1_MODE_DIGI_OFFSET				0x0			// uint8_t
#define VER1_MODE_WX_OFFSET					0x1			// uint8_t
#define VER1_MODE_WX_UMB_OFFSET				0x2			// uint8_t
#define VER1_MODE_WX_MODBUS_OFFSET			0x3			// uint8_t
#define VER1_MODE_WX_DAVIS_OFFSET			0x4			// uint8_t
#define VER1_MODE_WX_MS5611_OR_BME_OFFSET	0x5			// uint8_t
#define VER1_MODE_WX_ANEMOMETER_CONST_OFFSET	0x6			// uint8_t
#define VER1_MODE_WX_DUST_SENSOR_OFFSET		0x7			// uint8_t
#define VER1_MODE_WX_PT_SENSOR_OFFSET		0x8			// uint8_t
#define VER1_MODE_VICTRON_OFFSET				0x9			// uint8_t
#define VER1_MODE_DIGI_VISCOUS_OFFSET		0xA			// uint8_t
#define VER1_MODE_DIGI_ONLY_SSID_OFFSET		0xB			// uint8_t
#define VER1_MODE_DIGI_VISCOUS_DELAY_OFFSET	0xC			// uint8_t
#define VER1_MODE_DIGI_DELAY_100MSEC_OFFSET	0xD			// uint8_t
#define VER1_MODE_POWERSAVE_OFFSET			0xE			// uint8_t
#define VER1_MODE_POWERSAVE_KEEP_GSM_OFFSET	0xF			// uint8_t
#define VER1_MODE_GSM_OFFSET					0x10		// uint8_t
#define VER1_MODE_NVM_LOGGER_OFFSET			0x11		// uint8_t
#define VER1_MODE_POWERSAVE_AGGRESSIVE_SCHEDULE_START	0x12	// uint8_t
#define VER1_MODE_POWERSAVE_AGGRESSIVE_SCHEDULE_STOP		0x13	// uint8_t
#define VER1_MODE_FANET_TRANSMIT_OFFSET		0x14		// uint8_t
#define VER1_MODE_FANET_RECEIVE_OFFSET		0x15		// uint8_t

#define VER1_SOURCE_TEMPERATURE_OFFSET		0x0			// uint8_t
#define VER1_SOURCE_PRESSURE_OFFSET			0x1			// uint8_t
#define VER1_SOURCE_HUMIDITY_OFFSET			0x2			// uint8_t
#define VER1_SOURCE_WIND_OFFSET				0x3			// uint8_t
#define VER1_SOURCE_TEMPERATURE_TELEMETRY_OFFSET	0x4		// uint8_t

#define VER1_UMB_SLAVE_CLASS_OFFSET			0x0			// uint16_t
#define VER1_UMB_SLAVE_ID_OFFSET				0x2			// uint16_t
#define VER1_UMB_CHANNEL_WINDSPEED			0x4			// uint16_t
#define VER1_UMB_CHANNEL_WINDGUST			0x6			// uint16_t
#define VER1_UMB_CHANNEL_WINDDIRECTION		0x8			// uint16_t
#define VER1_UMB_CHANNEL_TEMPERATURE			0xA			// uint16_t
#define VER1_UMB_CHANNEL_QNH					0xC			// uint16_t
#define VER1_UMB_SERIAL_SPEED				0xE			// uint16_t

#define VER1_RTU_SLAVE_SPEED_OFFSET			0x0			// uint16_t
#define VER1_RTU_SLAVE_PARITY_SPEED			0x2			// uint8_t
#define VER1_RTU_SLAVE_STOP_BITS_OFFSET		0x3			// uint8_t
#define VER1_RTU_USE_FULL_WIND_DATA_OFFSET	0x4			// uint8_t
#define VER1_RTU_TEMPERATURE_SRC_OFFSET		0x5			// uint8_t
#define VER1_RTU_HUMIDITY_SRC_OFFSET			0x6			// uint8_t
#define VER1_RTU_PRESSURE_SRC_OFFSET			0x7			// uint8_t
#define VER1_RTU_WIND_DIR_OFFSET				0x8			// uint8_t
#define VER1_RTU_WIND_SPEED_OFFSET			0x9			// uint8_t
#define VER1_RTU_WIND_GUSTS_OFFSET			0xA			// uint8_t

#define VER1_RTU_SLAVE_CONFIG_BLOCK_OFFSET	0xB
#define VER1_RTU_SLAVE_CONFIG_BLOCK_SIZE		0xC
#define VER1_RTU_SLAVE_HOW_MANY				0x6

#define VER1_RTU_X_BUS_ADDRESS			0x0
#define VER1_RTU_X_FUNCTION				0x1
#define VER1_RTU_X_REGUSTER_ADDR			0x3
#define VER1_RTU_X_LENGHT				0x5
#define VER1_RTU_X_SCALLING_A			0x7
#define VER1_RTU_X_SCALLING_B			0x8
#define VER1_RTU_X_SCALLING_C			0x9
#define VER1_RTU_X_SCALLING_D			0xA
#define VER1_RTU_X_UNSIGNED_SIGNED		0xB

#define VER1_GSM_PIN_OFFSET				0x0		// string - max ln 5
		#define VER1_GSM_PIN_LENGHT		5
#define VER1_GSM_APN_OFFSET				0x5		// string - max ln 24
		#define VER1_GSM_APN_LENGHT		24
#define VER1_GSM_USERNAME_OFFSET			0x1D	// string - max ln 24
		#define VER1_GSM_USERNAME_LEN	24
#define VER1_GSM_PASSWORD_OFFSET			0x35	// string - max ln 24
		#define VER1_GSM_PASSWORD_LEN	24
#define VER1_GSM_API_ENABLE_OFFSET		0x4D	// uint8_t
#define VER1_GSM_API_BASE_URL_OFFSET		0x4E	// string - max ln 64
	#define VER1_GSM_API_BASE_URL_LEN	64
#define VER1_GSM_API_STATION_NAME_OFFSET	0x8E	// string - max ln 32
	#define VER1_GSM_API_STATION_NAME_LN	32
#define VER1_GSM_APRSIS_ENABLE			0xAE	// uint8_t
#define VER1_GSM_APRSIS_SERVER_OFFSET	0xAF	// string - max ln 64
	#define VER1_GSM_APRSIS_SERVER_LN	64
#define VER1_GSM_APRSIS_PORT_OFFSET		0xF0	// uint16_t
	#define VER1_GSM_APRSIS_PORT_LN		2
#define VER1_GSM_APRSIS_PASSCODE_OFFSET	0xF4	// string - max ln 8
#define VER1_GSM_SMS_WX_INFO_OFFSET		0xF8	// uint8_t
#define VER1_GSM_SMS_WX_INF_FIRST_OFFSET	0xF9	// string - max ln 12
	#define VER1_GSM_SMS_WX_INF_FIRST_LN	12
#define VER1_GSM_SMS_WX_INF_SECOND_OFFSET	0x105	// string - max ln 12
	#define VER1_GSM_SMS_WX_INF_SECOND_LN	12

// layout matches config_data_compatibility_version_t from firmware
#define VER1_COMPAT_MODE_OFFSET			0x0		// uint64_t
#define VER1_COMPAT_BASIC_OFFSET			0x8		// uint64_t
#define VER1_COMPAT_SOURCES_OFFSET		0x10	// uint64_t
#define VER1_COMPAT_UMB_OFFSET			0x18	// uint64_t
#define VER1_COMPAT_RTU_OFFSET			0x20	// uint64_t
#define VER1_COMPAT_GSM_OFFSET			0x28	// uint64_t


#endif /* SRC_CONFIG_VER1MAP_H_ */
