/*
 * SoftwareToConfigVersion.h
 *
 *  Created on: Dec 7, 2026
 *      Author: mateusz
 */

#ifndef SHARED_CONFIG_SOFTWARETOCONFIGVERSION_H_
#define SHARED_CONFIG_SOFTWARETOCONFIGVERSION_H_

#include <memory>

#include "ConfigVer0.h"
#include "ConfigVer1.h"

struct SoftwareToConfigVersion {

	static std::shared_ptr<IConfigurationManager>
	createConfigManager (const std::vector<uint8_t> &data, const std::string &swVersion)
	{
		const char first = swVersion[0];
		const char second = swVersion[1];

		if (first == 'E' || (first == 'F' && second == 'A')) {
			return std::make_shared<Ver0::ConfigurationManager> (data, swVersion);
		}
		else if (first == 'F' && second == 'B') {
			return std::make_shared<Ver1::ConfigurationManager> (data, swVersion);
		}
		else {
			std::cout << "E = createConfigManager, swVersion: " << swVersion << std::endl;
			throw std::range_error ("Unsupported software version");
		}
	}

	static std::shared_ptr<IConfigurationManager> createConfigManager (const std::string &swVersion)
	{
		const char first = swVersion[0];
		const char second = swVersion[1];

		if (first == 'E' || (first == 'F' && second == 'A')) {
			return std::make_shared<Ver0::ConfigurationManager> ();
		}
		else if (first == 'F' && second == 'B') {
			return std::make_shared<Ver1::ConfigurationManager> ();
		}
		else {
			std::cout << "E = createConfigManager, swVersion: " << swVersion << std::endl;
			throw std::range_error ("Unsupported software version");
		}
	}
};

#endif /* SHARED_CONFIG_SOFTWARETOCONFIGVERSION_H_ */
