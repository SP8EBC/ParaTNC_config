/*
 * ValidateVer0.cpp
 *
 *  Created on: Aug 27, 2022
 *      Author: mateusz
 */

#include "stdafx.h"

#include "ValidateVer0.h"
#include "Ver0Map.h"
#include "../crc/crc_.h"

#include <iostream>
#include <vector>

ValidateVer0::~ValidateVer0() {
	// TODO Auto-generated destructor stub
}

/**
 * This member function applies also for ConfigVer1.cpp/ConfigVer1.h
 * @param dataFromTnc
 * @return
 */
bool ValidateVer0::checkValidate(std::vector<uint8_t> & dataFromTnc) {

	if (dataFromTnc.size() < VER0_CRC_OFFSET)
	{
		return false;
	}

	uint32_t calculatedCrc = 0;

	// last four bytes of a configuration blocks holds the CRC32 value itself.
	// four bytes before CRC is used to store programming timestamp,
	// which is not included into CRC calculation.
	// four bytes AFTER a crc is not used at all and is kept due to
	// STM32L4xx target limitations which require 64 bit aligned write block size
	uint32_t crcAreaLn = (uint32_t)(VER0_CONFIG_BLOCK_SIZE - 12) & 0x7FFFFFFFU;

	// data are stored in litte endian order
	uint32_t crcFromFrame = 	(dataFromTnc.at(crcAreaLn + 4)) |
								(dataFromTnc.at(crcAreaLn + 5) << 8) |
								(dataFromTnc.at(crcAreaLn + 6) << 16) |
								(dataFromTnc.at(crcAreaLn + 7) << 24);

#if defined (_MSC_VER) && (_MSC_VER <= 1400)
	calculatedCrc = calcCRC32std(&dataFromTnc[0], crcAreaLn, 0x04C11DB7, 0xFFFFFFFF, 0, 0, 0);
#else
	calculatedCrc = calcCRC32std(dataFromTnc.data(), crcAreaLn, 0x04C11DB7, 0xFFFFFFFF, 0, 0, 0);
#endif
	std::cout << "D = ValidateVer0::checkValidate, calculatedCrc: 0x" << std::hex << (int)calculatedCrc  << ", frame crcFromFrame: 0x" << crcFromFrame << std::dec << std::endl;

	if (calculatedCrc == crcFromFrame) {
		return true;
	}

	return false;
}

bool ValidateVer0::recalculateChecksum(std::vector<uint8_t> & dataFromTnc) {

	if (dataFromTnc.size() < VER0_CRC_OFFSET)
	{
		return false;
	}

	uint32_t crcAreaLn = (uint32_t)(VER0_CONFIG_BLOCK_SIZE - 12) & 0x7FFFFFFFU;

#if defined (_MSC_VER) && (_MSC_VER <= 1400)
	const uint32_t calculatedCrc = calcCRC32std(&dataFromTnc[0], crcAreaLn, 0x04C11DB7, 0xFFFFFFFF, 0, 0, 0);
#else
	const uint32_t calculatedCrc = calcCRC32std(dataFromTnc.data(), crcAreaLn, 0x04C11DB7, 0xFFFFFFFF, 0, 0, 0);
#endif

	dataFromTnc[crcAreaLn + 4] = (calculatedCrc & 0x000000FFu);
	dataFromTnc[crcAreaLn + 5] = (calculatedCrc & 0x0000FF00u) >> 8;
	dataFromTnc[crcAreaLn + 6] = (calculatedCrc & 0x00FF0000u) >> 16;
	dataFromTnc[crcAreaLn + 7] = (calculatedCrc & 0xFF000000u) >> 24;

	return true;
}
