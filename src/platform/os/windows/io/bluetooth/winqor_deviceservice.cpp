// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/winqor_deviceservice.md

#include "src/configuration/configuration.h"

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

#include "winqor_deviceservice.h"
#include "radiolist.h"
#include "radioinfo.h"
#include "types.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/bthprops/radio.h"
#include "src/platform/os/windows/api_layer/bthprops/discovery.h"

namespace qor { namespace io { namespace win { namespace bluetooth {

	//The portable interface spells radio handles as unsigned long (task-mandated); the api_layer
	//takes void*. A Win64 HANDLE is 64-bit, so the unsigned long form truncates on the way in; the
	//cast restores pointer width for the call.
	static void* ToRadioHandle(unsigned long radioHandle)
	{
		return reinterpret_cast<void*>(static_cast<std::uintptr_t>(radioHandle));
	}

	//Copies a BLUETOOTH szName buffer into a std::wstring, stopping at the first null terminator.
	static std::wstring CopySzName(const WCHAR* szName, size_t maxChars)
	{
		size_t nameChars = 0;
		while (nameChars < maxChars && szName[nameChars] != L'\0')
		{
			++nameChars;
		}
		return std::wstring(szName, nameChars);
	}

	WindowsDeviceService::WindowsDeviceService()
	{
	}

	WindowsDeviceService::~WindowsDeviceService()
	{
	}

	std::vector<io::bluetooth::BluetoothRadioInfo> WindowsDeviceService::EnumerateRadios()
	{
		RadioList radios;
		std::vector<io::bluetooth::BluetoothRadioInfo> result;
		result.reserve(radios.RadioCount());
		for (size_t index = 0; index < radios.RadioCount(); ++index)
		{
			RadioInfo radio(radios, index);
			io::bluetooth::BluetoothRadioInfo info;
			info.address = radio.Address();
			info.name = radio.Name();
			info.classOfDevice = radio.Class();
			info.manufacturer = radio.Manufacturer();
			result.push_back(info);
		}
		return result;
	}

	std::vector<io::bluetooth::BluetoothDeviceInfo> WindowsDeviceService::EnumerateDevices()
	{
		std::vector<io::bluetooth::BluetoothDeviceInfo> devices;

		//No inquiry (fIssueInquiry FALSE): enumerate the devices the stack already knows
		//(remembered/connected/authenticated). Discovery/inquiry is category-3 scope (purpose.md).
		::BLUETOOTH_DEVICE_SEARCH_PARAMS searchParams{};
		searchParams.dwSize = sizeof(searchParams);
		searchParams.fReturnAuthenticated = TRUE;
		searchParams.fReturnRemembered = TRUE;
		searchParams.fReturnUnknown = TRUE;
		searchParams.fReturnConnected = TRUE;
		searchParams.fIssueInquiry = FALSE;
		searchParams.cTimeoutMultiplier = 0;
		searchParams.hRadio = nullptr;

		::BLUETOOTH_DEVICE_INFO deviceInfo{};
		deviceInfo.dwSize = sizeof(deviceInfo);
		void* hFind = qor::win::api::BthProps::BluetoothFindFirstDevice(&searchParams, &deviceInfo);
		if (hFind == nullptr)
		{
			//No devices present (ERROR_NO_MORE_ITEMS): an empty list, not a failure.
			return devices;
		}

		do
		{
			io::bluetooth::BluetoothDeviceInfo info;
			info.address = deviceInfo.Address.ullLong;
			info.classOfDevice = deviceInfo.ulClassofDevice;
			info.isConnected = deviceInfo.fConnected != FALSE;
			info.isPaired = deviceInfo.fAuthenticated != FALSE;
			info.name = CopySzName(deviceInfo.szName, sizeof(deviceInfo.szName) / sizeof(deviceInfo.szName[0]));
			devices.push_back(info);

			deviceInfo.dwSize = sizeof(deviceInfo);
			if (qor::win::api::BthProps::BluetoothFindNextDevice(hFind, &deviceInfo) == FALSE)
			{
				break;
			}
		} while (true);

		qor::win::api::BthProps::BluetoothFindDeviceClose(hFind);
		return devices;
	}

	bool WindowsDeviceService::StartDiscovery(unsigned long radioHandle, unsigned long duration)
	{
		//bthprops.cpl exposes no duration/inquiry entry point; enabling discovery is instantaneous.
		(void)duration;
		qor::win::api::BthProps::BluetoothEnableDiscovery(ToRadioHandle(radioHandle), TRUE);
		return true;
	}

	bool WindowsDeviceService::StopDiscovery(unsigned long radioHandle)
	{
		qor::win::api::BthProps::BluetoothEnableDiscovery(ToRadioHandle(radioHandle), FALSE);
		return true;
	}

	bool WindowsDeviceService::IsDiscoveryActive(unsigned long radioHandle)
	{
		return qor::win::api::BthProps::BluetoothIsDiscoverable(ToRadioHandle(radioHandle)) != FALSE;
	}

	bool WindowsDeviceService::EnableDiscovery(unsigned long radioHandle, bool enabled)
	{
		qor::win::api::BthProps::BluetoothEnableDiscovery(ToRadioHandle(radioHandle), enabled ? TRUE : FALSE);
		return true;
	}

	bool WindowsDeviceService::EnableIncomingConnections(unsigned long radioHandle, bool enabled)
	{
		qor::win::api::BthProps::BluetoothEnableIncomingConnections(ToRadioHandle(radioHandle), enabled ? TRUE : FALSE);
		return true;
	}

	io::bluetooth::BluetoothDeviceInfo WindowsDeviceService::GetDeviceInfo(io::bluetooth::BluetoothAddress address)
	{
		io::bluetooth::BluetoothDeviceInfo info{};

		::BLUETOOTH_DEVICE_INFO deviceInfo{};
		deviceInfo.dwSize = sizeof(deviceInfo);
		deviceInfo.Address.ullLong = address;

		//NULL radio handle: the stack iterates all radios. Checked wrapper - an unknown device
		//raises (ERROR_NOT_FOUND) rather than returning a default.
		qor::win::api::BthProps::BluetoothGetDeviceInfo(nullptr, &deviceInfo);

		info.address = deviceInfo.Address.ullLong;
		info.classOfDevice = deviceInfo.ulClassofDevice;
		info.isConnected = deviceInfo.fConnected != FALSE;
		info.isPaired = deviceInfo.fAuthenticated != FALSE;
		info.name = CopySzName(deviceInfo.szName, sizeof(deviceInfo.szName) / sizeof(deviceInfo.szName[0]));
		return info;
	}

	bool WindowsDeviceService::IsDeviceConnectable(io::bluetooth::BluetoothAddress address)
	{
		//bthprops.cpl has no per-device connectable query; a device the stack enumerates
		//(remembered/connected/authenticated) is treated as connectable.
		for (const io::bluetooth::BluetoothDeviceInfo& device : EnumerateDevices())
		{
			if (device.address == address)
			{
				return true;
			}
		}
		return false;
	}

}}}} //qor::io::win::bluetooth