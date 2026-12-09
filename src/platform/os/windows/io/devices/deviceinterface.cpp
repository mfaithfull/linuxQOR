// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinterface.md

#include "src/configuration/configuration.h"

#include <algorithm>
#include <string>
#include <vector>

#include "bufferlengthhandler.h"
#include "deviceinterface.h"
#include "deviceinfolist.h"
#include "inffile.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//Re-enumerates the interface's native struct over the owning list's handle, then calls
	//SetupDiGetDeviceInterfaceDetail with the two-pass buffer/RequiredSize retry pattern.
	qor::platform::win::DeviceInterfaceDetail DeviceInterface::GetDetail() const
	{
		qor::platform::win::DeviceInterfaceDetail detail{};
		if (m_list == nullptr)
		{
			return detail;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return detail;
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		//::GUID and qor::GUID are field-for-field identical layout.
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return detail;
		}
		//Two-pass: probe with null buffer to get RequiredSize, then allocate and fill.
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDeviceInterfaceDetailW(deviceInfoSet, &interfaceData, nullptr, 0, &requiredSize, nullptr);
		}
		if (requiredSize == 0)
		{
			return detail;
		}
		std::vector<uint8_t> buffer(requiredSize, 0);
		auto* detailData = reinterpret_cast<::SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buffer.data());
		detailData->cbSize = sizeof(::SP_DEVICE_INTERFACE_DETAIL_DATA_W);
		if (qor::win::api::SetupApi::SetupDiGetDeviceInterfaceDetailW(deviceInfoSet, &interfaceData, detailData, requiredSize, &requiredSize, nullptr))
		{
			detail.cbSize = sizeof(detail);
			size_t chars = (requiredSize - sizeof(DWORD)) / sizeof(wchar_t);
			if (chars > 0 && chars < static_cast<size_t>(qor::platform::win::MaxDevicePathLen))
			{
				for (size_t i = 0; i < chars; ++i)
				{
					detail.DevicePath[i] = detailData->DevicePath[i];
				}
			}
		}
		return detail;
	}

	qor::GUID DeviceInterface::InterfaceClass() const
	{
		return m_interfaceClassGuid;
	}

	DeviceInterface DeviceInterface::Alias(const qor::GUID& interfaceClassGuid) const
	{
		if (m_list == nullptr)
		{
			return DeviceInterface();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return DeviceInterface();
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return DeviceInterface();
		}
		::GUID nativeAliasClassGuid = *reinterpret_cast<const ::GUID*>(&interfaceClassGuid);
		::SP_DEVICE_INTERFACE_DATA aliasInterfaceData;
		aliasInterfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		if (qor::win::api::SetupApi::SetupDiGetDeviceInterfaceAlias(deviceInfoSet, &interfaceData, &nativeAliasClassGuid, &aliasInterfaceData))
		{
			//The alias descriptor holds the returned native data plus the list back-reference.
			return DeviceInterface(*const_cast<DeviceInfoList*>(m_list), m_deviceIndex, 0, interfaceClassGuid);
		}
		return DeviceInterface();
	}

	bool DeviceInterface::SetDefault(unsigned long flags)
	{
		if (m_list == nullptr)
		{
			return false;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return false;
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiSetDeviceInterfaceDefault(deviceInfoSet, &interfaceData, static_cast<DWORD>(flags), nullptr) != FALSE;
	}

	bool DeviceInterface::Remove()
	{
		if (m_list == nullptr)
		{
			return false;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return false;
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiRemoveDeviceInterface(deviceInfoSet, &interfaceData) != FALSE;
	}

	RegKey DeviceInterface::CreateRegKey(unsigned long samDesired)
	{
		if (m_list == nullptr)
		{
			return RegKey();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return RegKey();
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return RegKey();
		}
		HKEY hKey = qor::win::api::SetupApi::SetupDiCreateDeviceInterfaceRegKeyW(deviceInfoSet, &interfaceData, 0, static_cast<REGSAM>(samDesired), nullptr, nullptr);
		return RegKey(hKey);
	}

	//SetupDiCreateDeviceInterfaceRegKeyW with the INF parameters restored (D158 section 4 closes the
	//D155 section 2 deferral): the native HINF passes through the scaffold's portable native-handle
	//accessor and the section name goes straight into the W export as PCWSTR. A null InfFile folds
	//into a null RegKey; no throw. Creating is mutating - compile-verified only, never executed (D151).
	RegKey DeviceInterface::CreateRegKey(unsigned long samDesired, const InfFile& inf, const std::wstring& infSectionName)
	{
		if (m_list == nullptr || inf.IsNull())
		{
			return RegKey();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return RegKey();
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return RegKey();
		}
		HKEY hKey = qor::win::api::SetupApi::SetupDiCreateDeviceInterfaceRegKeyW(deviceInfoSet, &interfaceData, 0, static_cast<REGSAM>(samDesired), static_cast<::HINF>(inf.nativeHandle()), infSectionName.c_str());
		return RegKey(hKey);
	}

	RegKey DeviceInterface::OpenRegKey(unsigned long samDesired)
	{
		if (m_list == nullptr)
		{
			return RegKey();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return RegKey();
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return RegKey();
		}
		HKEY hKey = qor::win::api::SetupApi::SetupDiOpenDeviceInterfaceRegKey(deviceInfoSet, &interfaceData, 0, static_cast<REGSAM>(samDesired));
		return RegKey(hKey);
	}

	bool DeviceInterface::DeleteRegKey()
	{
		if (m_list == nullptr)
		{
			return false;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return false;
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiDeleteDeviceInterfaceRegKey(deviceInfoSet, &interfaceData, 0) != FALSE;
	}

	RegProperty DeviceInterface::GetProperty(const qor::platform::win::DevPropKey& key) const
	{
		RegProperty result;
		if (m_list == nullptr)
		{
			return result;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return result;
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return result;
		}
		::DEVPROPKEY nativeKey;
		nativeKey.fmtid = *reinterpret_cast<const ::GUID*>(&key.FmtId);
		nativeKey.pid = key.Pid;
		::DEVPROPTYPE propertyType = 0;
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDeviceInterfacePropertyW(deviceInfoSet, &interfaceData, &nativeKey, &propertyType, nullptr, 0, &requiredSize, 0);
		}
		if (requiredSize == 0)
		{
			return result;
		}
		std::vector<uint8_t> buffer(requiredSize, 0);
		if (qor::win::api::SetupApi::SetupDiGetDeviceInterfacePropertyW(deviceInfoSet, &interfaceData, &nativeKey, &propertyType, buffer.data(), requiredSize, &requiredSize, 0))
		{
			result.type = static_cast<qor::platform::win::RegPropertyType>(propertyType);
			if (propertyType == DEVPROP_TYPE_STRING || propertyType == DEVPROP_TYPE_STRING_LIST)
			{
				size_t chars = requiredSize / sizeof(wchar_t);
				if (chars > 0)
				{
					result.text.assign(reinterpret_cast<wchar_t*>(buffer.data()), chars);
				}
			}
			else if (propertyType == DEVPROP_TYPE_UINT32 || propertyType == DEVPROP_TYPE_INT32)
			{
				result.numeric = *reinterpret_cast<unsigned long*>(buffer.data());
			}
			else if (propertyType == DEVPROP_TYPE_BINARY || propertyType == DEVPROP_TYPE_BYTE)
			{
				result.binary.assign(buffer.begin(), buffer.begin() + requiredSize);
			}
		}
		return result;
	}

	bool DeviceInterface::SetProperty(const qor::platform::win::DevPropKey& key, const RegProperty& property, unsigned long flags)
	{
		if (m_list == nullptr)
		{
			return false;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return false;
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return false;
		}
		::DEVPROPKEY nativeKey;
		nativeKey.fmtid = *reinterpret_cast<const ::GUID*>(&key.FmtId);
		nativeKey.pid = key.Pid;
		std::vector<uint8_t> buffer;
		::DEVPROPTYPE propertyType = DEVPROP_TYPE_NULL;
		switch (property.type)
		{
			case qor::platform::win::RegSz:
			case qor::platform::win::RegExpandSz:
			case qor::platform::win::RegMultiSz:
				buffer.resize(property.text.size() * sizeof(wchar_t) + sizeof(wchar_t));
				if (!property.text.empty())
				{
					std::copy(property.text.begin(), property.text.end(), reinterpret_cast<wchar_t*>(buffer.data()));
				}
				propertyType = property.type == qor::platform::win::RegMultiSz ? DEVPROP_TYPE_STRING_LIST : DEVPROP_TYPE_STRING;
				break;
			case qor::platform::win::RegDword:
				buffer.resize(sizeof(unsigned long));
				std::copy(reinterpret_cast<const uint8_t*>(&property.numeric), reinterpret_cast<const uint8_t*>(&property.numeric) + sizeof(unsigned long), buffer.begin());
				propertyType = DEVPROP_TYPE_UINT32;
				break;
			case qor::platform::win::RegBinary:
				buffer = property.binary;
				propertyType = DEVPROP_TYPE_BINARY;
				break;
			default:
				return false;
		}
		return qor::win::api::SetupApi::SetupDiSetDeviceInterfacePropertyW(deviceInfoSet, &interfaceData, &nativeKey, propertyType, buffer.data(), static_cast<DWORD>(buffer.size()), static_cast<DWORD>(flags)) != FALSE;
	}

	std::vector<qor::platform::win::DevPropKey> DeviceInterface::GetPropertyKeys()
	{
		std::vector<qor::platform::win::DevPropKey> keys;
		if (m_list == nullptr)
		{
			return keys;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return keys;
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&m_interfaceClassGuid);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, static_cast<DWORD>(m_interfaceIndex), &interfaceData))
		{
			return keys;
		}
		DWORD requiredCount = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDeviceInterfacePropertyKeys(deviceInfoSet, &interfaceData, nullptr, 0, &requiredCount, 0);
		}
		if (requiredCount == 0)
		{
			return keys;
		}
		std::vector<::DEVPROPKEY> nativeKeys(requiredCount);
		if (qor::win::api::SetupApi::SetupDiGetDeviceInterfacePropertyKeys(deviceInfoSet, &interfaceData, nativeKeys.data(), requiredCount, &requiredCount, 0))
		{
			keys.reserve(requiredCount);
			for (DWORD i = 0; i < requiredCount; ++i)
			{
				qor::platform::win::DevPropKey portable;
				portable.FmtId = *reinterpret_cast<const qor::GUID*>(&nativeKeys[i].fmtid);
				portable.Pid = nativeKeys[i].pid;
				keys.push_back(portable);
			}
		}
		return keys;
	}

}}}}//qor::io::win::devices