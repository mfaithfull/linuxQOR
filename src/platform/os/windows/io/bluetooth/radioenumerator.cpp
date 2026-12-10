// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/radioenumerator.md

#include "src/configuration/configuration.h"

#include <string>
#include <utility>
#include <vector>
#include <cwctype>

#include "radioenumerator.h"
#include "radioinfo.h"
#include "radiolist.h"
#include "types.h"
#include "src/platform/os/windows/common/constants.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"
#include "src/platform/os/windows/io/devices/deviceinterface.h"

namespace qor { namespace io { namespace win { namespace bluetooth {

	//The radio device interface GUID as qor::GUID; the two layouts are field-for-field
	//identical (deviceinfolist.cpp precedent).
	static const qor::GUID* GetRadioInterfaceGuid()
	{
		return reinterpret_cast<const qor::GUID*>(&qor::platform::win::DevInterfaceBluetoothRadio);
	}

	const qor::GUID* RadioEnumerator::RadioInterfaceGuid()
	{
		return GetRadioInterfaceGuid();
	}

	static qor::platform::win::DeviceScanFlags RadioDeviceScanFlags()
	{
		return static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::DeviceInterface | qor::platform::win::Present);
	}

	//BD_ADDR from the ullLong, most significant pair first, in "AABBCCDDEEFF" or
	//"AA:BB:CC:DD:EE:FF" form.
	static std::wstring AddressToText(BluetoothAddress address, bool colonSeparated)
	{
		static const wchar_t* digits = L"0123456789ABCDEF";
		std::wstring text;
		for (size_t i = 0; i < 6; ++i)
		{
			unsigned pair = static_cast<unsigned>((address >> (8 * (5 - i))) & 0xFF);
			if (colonSeparated && i > 0)
			{
				text.push_back(L':');
			}
			text.push_back(digits[(pair >> 4) & 0x0F]);
			text.push_back(digits[pair & 0x0F]);
		}
		return text;
	}

	//The byte-reversed address, so matching covers both BD_ADDR byte orders.
	static BluetoothAddress ReverseAddress(BluetoothAddress address)
	{
		BluetoothAddress reversed = 0;
		for (size_t i = 0; i < 6; ++i)
		{
			reversed = (reversed << 8) | ((address >> (8 * i)) & 0xFF);
		}
		return reversed;
	}

	static std::wstring ToUpperText(const std::wstring& text)
	{
		std::wstring upper = text;
		for (wchar_t& c : upper)
		{
			c = std::towupper(c);
		}
		return upper;
	}

	static bool ContainsIgnoreCase(const std::wstring& haystack, const std::wstring& needle)
	{
		if (needle.empty())
		{
			return false;
		}
		return ToUpperText(haystack).find(ToUpperText(needle)) != std::wstring::npos;
	}

	//Address match: either BD_ADDR byte order, plain or colon form, inside the instance ID.
	static bool MatchesAddress(const std::wstring& instanceId, BluetoothAddress address)
	{
		return ContainsIgnoreCase(instanceId, AddressToText(address, false)) ||
			ContainsIgnoreCase(instanceId, AddressToText(address, true)) ||
			ContainsIgnoreCase(instanceId, AddressToText(ReverseAddress(address), false)) ||
			ContainsIgnoreCase(instanceId, AddressToText(ReverseAddress(address), true));
	}

	//Name match: case-insensitive equality or containment between radio name and description.
	static bool MatchesName(const std::wstring& radioName, const std::wstring& description)
	{
		if (radioName.empty() || description.empty())
		{
			return false;
		}
		const std::wstring name = ToUpperText(radioName);
		const std::wstring upper = ToUpperText(description);
		return name == upper || name.find(upper) != std::wstring::npos || upper.find(name) != std::wstring::npos;
	}

	RadioEnumerator::RadioEnumerator()
	{
	}

	std::vector<RadioInfo> RadioEnumerator::EnumerateRadios()
	{
		m_radios = RadioList();
		m_devices = qor::io::win::devices::DeviceInfoList::GetClassDevs(GetRadioInterfaceGuid(), nullptr, RadioDeviceScanFlags(), nullptr);
		std::vector<RadioInfo> radios;
		radios.reserve(m_radios.RadioCount());
		for (size_t index = 0; index < m_radios.RadioCount(); ++index)
		{
			radios.push_back(RadioInfo(m_radios, index, m_devices));
		}
		return radios;
	}

	qor::io::win::devices::DeviceInfoList RadioEnumerator::EnumerateDeviceInterfaces()
	{
		return qor::io::win::devices::DeviceInfoList::GetClassDevs(GetRadioInterfaceGuid(), nullptr, RadioDeviceScanFlags(), nullptr);
	}

	std::vector<RadioDescriptor> RadioEnumerator::CrossReference()
	{
		std::vector<RadioDescriptor> descriptors;
		RadioList radios;
		qor::io::win::devices::DeviceInfoList devices = qor::io::win::devices::DeviceInfoList::GetClassDevs(GetRadioInterfaceGuid(), nullptr, RadioDeviceScanFlags(), nullptr);
		
		//GetClassDevs may not filter by interface class; keep only devices exposing the radio interface.
		std::vector<size_t> radioDevices;
		const size_t deviceCount = devices.DeviceCount();
		for (size_t deviceIndex = 0; deviceIndex < deviceCount; ++deviceIndex)
		{
			qor::io::win::devices::DeviceInfo device = devices.At(deviceIndex);
			if (!devices.EnumInterface(device, *GetRadioInterfaceGuid(), 0).IsNull())
			{
				radioDevices.push_back(deviceIndex);
			}
		}
		
		// For category 1 Bluetooth radios, match by position (first radio to first device, etc.)
		// since the Bluetooth API radio name and Setup API device description are fundamentally different.
		size_t radioCount = radios.RadioCount();
		for (size_t radioIndex = 0; radioIndex < radioCount; ++radioIndex)
		{
			RadioInfo radio(radios, radioIndex);
			RadioDescriptor descriptor;
			descriptor.address = radio.Address();
			descriptor.name = radio.Name();
			descriptor.radioClass = radio.Class();
			descriptor.manufacturer = radio.Manufacturer();
			
			// Match by position: radio[i] matches device[i] if both exist
			if (radioIndex < radioDevices.size())
			{
				size_t deviceIndex = radioDevices[radioIndex];
				qor::io::win::devices::DeviceInfo device = devices.At(deviceIndex);
				descriptor.instanceId = device.InstanceId();
				descriptor.description = device.Description();
				
				qor::io::win::devices::DeviceInterface radioInterface = devices.EnumInterface(device, *GetRadioInterfaceGuid(), 0);
				if (!radioInterface.IsNull())
				{
					descriptor.devicePath = std::wstring(radioInterface.GetDetail().DevicePath);
				}
			}
			
			descriptors.push_back(std::move(descriptor));
		}
		
		return descriptors;
	}

	//Cross-reference: the first device exposing the radio interface whose instance ID carries
	//this radio's address or whose description matches its name; null when nothing matches.
	qor::io::win::devices::DeviceInfo RadioInfo::GetDeviceInfo() const
	{
		if (IsNull() || m_devices == nullptr)
		{
			return qor::io::win::devices::DeviceInfo();
		}
		const BluetoothAddress address = Address();
		const std::wstring name = Name();
		const size_t deviceCount = m_devices->DeviceCount();
		for (size_t deviceIndex = 0; deviceIndex < deviceCount; ++deviceIndex)
		{
			qor::io::win::devices::DeviceInfo device = m_devices->At(deviceIndex);
			if (m_devices->EnumInterface(device, *GetRadioInterfaceGuid(), 0).IsNull())
			{
				continue;
			}
			if (MatchesAddress(device.InstanceId(), address) || MatchesName(name, device.Description()))
			{
				return device;
			}
		}
		return qor::io::win::devices::DeviceInfo();
	}

	std::wstring RadioInfo::GetInstance() const
	{
		return GetDeviceInfo().InstanceId();
	}

	std::wstring RadioInfo::GetDevicePath() const
	{
		if (IsNull() || m_devices == nullptr)
		{
			return std::wstring();
		}
		qor::io::win::devices::DeviceInfo device = GetDeviceInfo();
		if (device.IsNull())
		{
			return std::wstring();
		}
		qor::io::win::devices::DeviceInterface radioInterface = m_devices->EnumInterface(device, *GetRadioInterfaceGuid(), 0);
		if (radioInterface.IsNull())
		{
			return std::wstring();
		}
		return std::wstring(radioInterface.GetDetail().DevicePath);
	}

	qor::io::win::devices::RegProperty RadioInfo::GetRegistryProperty(const qor::platform::win::DevPropKey& key) const
	{
		qor::io::win::devices::DeviceInfo device = GetDeviceInfo();
		if (device.IsNull())
		{
			return qor::io::win::devices::RegProperty{};
		}
		return device.GetProperty(key);
	}

}}}} //qor::io::win::bluetooth