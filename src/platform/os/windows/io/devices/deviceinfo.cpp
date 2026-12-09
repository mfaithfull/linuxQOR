// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinfo.md

#include "src/configuration/configuration.h"

#include <algorithm>
#include <vector>

#include "bufferlengthhandler.h"
#include "deviceinfo.h"
#include "deviceinfolist.h"
#include "src/platform/os/windows/common/constants.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {


	//SetupDiGetCustomDeviceProperty, SetupDiGetDeviceRegistryProperty and SetupDiGetDeviceProperty report
	//outcomes this wrapper recovers from rather than surfaces: ERROR_INSUFFICIENT_BUFFER, where RequiredSize
	//holds the needed size and the read is retried with a larger buffer; ERROR_INVALID_DATA, which
	//SetupDiGetCustomDeviceProperty returns for a custom property no device exposes; ERROR_INVALID_REG_PROPERTY
	//(setupapi.h), which SetupDiGetDeviceRegistryProperty returns for a registry property the device does not
	//expose; and ERROR_NOT_FOUND, which setupapi returns for a device property key the device does not carry.
	//In the absent cases RequiredSize stays 0 and the read yields RegNone. Any other failure - an invalid
	//handle, access denied - is genuine and is left to propagate.
	bool ExpectedBufferLengthHandler::Handle(const qor::ErrorBase& error)
	{
		unsigned long winError = ::GetLastError();
		if(error.what().GetSeverity() != Severity::Continuable_Error)
		{
			return false;
		}
		if(winError == ERROR_INSUFFICIENT_BUFFER || winError == ERROR_INVALID_DATA || winError == ERROR_NOT_FOUND || winError == ERROR_INVALID_REG_PROPERTY)
		{
			return true;
		}
		return false;
	}

	//The descriptor holds no native struct of its own; the owning list's handle is the
	//source, so the class is read by re-enumerating the node at this descriptor's index.
	qor::GUID DeviceInfo::ClassGuid() const
	{
		if (m_list == nullptr)
		{
			return qor::null_guid;
		}
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (qor::win::api::SetupApi::SetupDiEnumDeviceInfo(
			static_cast<HDEVINFO>(m_list->ptr()), static_cast<DWORD>(m_index), &devInfoData))
		{
			//::GUID and qor::GUID are field-for-field identical layout.
			return *reinterpret_cast<const qor::GUID*>(&devInfoData.ClassGuid);
		}
		return qor::null_guid;
	}

	//The device description is the DEVPKEY_Device_DeviceDesc property; an absent or non-string read folds to empty.
	std::wstring DeviceInfo::Description() const
	{
		RegProperty property = GetProperty(qor::platform::win::DevPropKeyDeviceDeviceDesc);
		if (property.type == qor::platform::win::RegSz)
		{
			return property.text;
		}
		return std::wstring();
	}

	//The api_layer raises a continuable error for any FALSE return from
	//SetupDiGetCustomDeviceProperty. ExpectedBufferLengthHandler swallows the two recoverable
	//outcomes (insufficient buffer and absent property) so the sizing probe below populates
	//RequiredSize; a genuine failure still propagates. The probe sizes the buffer and the
	//property is then read into it, so there is no fixed-size silent failure.
	RegProperty DeviceInfo::GetCustomProperty(const std::wstring& name) const
	{
		RegProperty result;
		if (m_list == nullptr || name.empty())
		{
			return result;
		}
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(
			static_cast<HDEVINFO>(m_list->ptr()), static_cast<DWORD>(m_index), &devInfoData))
		{
			return result;
		}
		DWORD propertyRegDataType = 0;
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetCustomDevicePropertyW(
				static_cast<HDEVINFO>(m_list->ptr()), &devInfoData, name.c_str(), 0,
				&propertyRegDataType, nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			//The custom property is not present on this device: RegNone.
			return result;
		}
		std::vector<uint8_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupDiGetCustomDevicePropertyW(
			static_cast<HDEVINFO>(m_list->ptr()), &devInfoData, name.c_str(), 0,
			&propertyRegDataType, buffer.data(), requiredSize, &requiredSize))
		{
			//The DWORD from PropertyRegDataType maps directly to RegPropertyType
			//(RegNone=0, RegSz=1, RegExpandSz=2, RegBinary=3, RegDword=4, RegQword=11).
			auto type = static_cast<qor::platform::win::RegPropertyType>(propertyRegDataType);
			result.type = type;
			switch (type)
			{
				case qor::platform::win::RegSz:
				case qor::platform::win::RegExpandSz:
				{
					size_t chars = requiredSize / sizeof(wchar_t);
					if (chars > 0)
					{
						result.text.assign(reinterpret_cast<wchar_t*>(buffer.data()), chars);
					}
					break;
				}
				case qor::platform::win::RegBinary:
				{
					result.binary.assign(buffer.begin(), buffer.begin() + requiredSize);
					break;
				}
				case qor::platform::win::RegDword:
				case qor::platform::win::RegQword:
				{
					if (requiredSize >= sizeof(unsigned long))
					{
						result.numeric = *reinterpret_cast<unsigned long*>(buffer.data());
					}
					break;
				}
				default:
					break;
			}
		}
		return result;
	}

	//File-local marshalling helpers for the device properties family. qor::GUID and ::GUID are
	//field-for-field identical layout (guid.h vs the SDK's guiddef.h), so the property key structs
	//cross the boundary by reinterpret_cast. DEVPROPTYPE numbering differs from REG_* numbering
	//(devpropdef.h: DEVPROP_TYPE_STRING=0x12 vs REG_SZ=1, DEVPROP_TYPE_BINARY=0x1003 vs
	//REG_BINARY=3, DEVPROP_TYPE_UINT32=7 vs REG_DWORD=4), so SetupDiGetDeviceProperty results are
	//mapped before decoding, while registry property codes cast directly to RegPropertyType.

	static bool EnumDeviceInfoAt(HDEVINFO deviceInfoSet, size_t index, ::SP_DEVINFO_DATA& devInfoData)
	{
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		return qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(index), &devInfoData) != FALSE;
	}

	static ::DEVPROPKEY ToNativeDevPropKey(const qor::platform::win::DevPropKey& key)
	{
		::DEVPROPKEY native;
		native.fmtid = *reinterpret_cast<const ::GUID*>(&key.FmtId);
		native.pid = key.Pid;
		return native;
	}

	static qor::platform::win::DevPropKey ToPortableDevPropKey(const ::DEVPROPKEY& key)
	{
		qor::platform::win::DevPropKey portable;
		portable.FmtId = *reinterpret_cast<const qor::GUID*>(&key.fmtid);
		portable.Pid = key.pid;
		return portable;
	}

	static qor::platform::win::RegPropertyType MapDevPropTypeToRegType(::DEVPROPTYPE type)
	{
		switch (type)
		{
			case DEVPROP_TYPE_NULL:
				return qor::platform::win::RegNone;
			case DEVPROP_TYPE_STRING:
				return qor::platform::win::RegSz;
			case DEVPROP_TYPE_STRING_LIST:
				return qor::platform::win::RegMultiSz;
			case DEVPROP_TYPE_INT32:
			case DEVPROP_TYPE_UINT32:
				return qor::platform::win::RegDword;
			case DEVPROP_TYPE_INT64:
			case DEVPROP_TYPE_UINT64:
				return qor::platform::win::RegQword;
			case DEVPROP_TYPE_BYTE:
			case DEVPROP_TYPE_BINARY:
				return qor::platform::win::RegBinary;
			default:
				return qor::platform::win::RegNone;
		}
	}

	static void DecodeRegProperty(RegProperty& result, qor::platform::win::RegPropertyType type,
		const std::vector<uint8_t>& buffer, DWORD size)
	{
		result.type = type;
		switch (type)
		{
			case qor::platform::win::RegSz:
			case qor::platform::win::RegExpandSz:
			case qor::platform::win::RegMultiSz:
			{
				size_t chars = size / sizeof(wchar_t);
				if (chars > 0)
				{
					result.text.assign(reinterpret_cast<const wchar_t*>(buffer.data()), chars);
				}
				break;
			}
			case qor::platform::win::RegBinary:
			{
				result.binary.assign(buffer.begin(), buffer.begin() + size);
				break;
			}
			case qor::platform::win::RegDword:
			case qor::platform::win::RegQword:
			{
				if (size >= sizeof(unsigned long))
				{
					result.numeric = *reinterpret_cast<const unsigned long*>(buffer.data());
				}
				break;
			}
			default:
				break;
		}
	}

	static ::DEVPROPTYPE EncodeRegProperty(const RegProperty& property, std::vector<uint8_t>& buffer)
	{
		buffer.clear();
		switch (property.type)
		{
			case qor::platform::win::RegSz:
			case qor::platform::win::RegExpandSz:
			case qor::platform::win::RegMultiSz:
			{
				//resize zero-fills, so the terminating wchar_t stays NUL after the text is copied.
				buffer.resize(property.text.size() * sizeof(wchar_t) + sizeof(wchar_t));
				if (!property.text.empty())
				{
					std::copy(property.text.begin(), property.text.end(), reinterpret_cast<wchar_t*>(buffer.data()));
				}
				return property.type == qor::platform::win::RegMultiSz ?
					static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_STRING_LIST) : static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_STRING);
			}
			case qor::platform::win::RegDword:
			{
				unsigned long value = property.numeric;
				buffer.resize(sizeof(value));
				std::copy(reinterpret_cast<const uint8_t*>(&value), reinterpret_cast<const uint8_t*>(&value) + sizeof(value), buffer.begin());
				return static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_UINT32);
			}
			case qor::platform::win::RegQword:
			{
				unsigned long long value = property.numeric;
				buffer.resize(sizeof(value));
				std::copy(reinterpret_cast<const uint8_t*>(&value), reinterpret_cast<const uint8_t*>(&value) + sizeof(value), buffer.begin());
				return static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_UINT64);
			}
			case qor::platform::win::RegBinary:
			{
				buffer = property.binary;
				return static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_BINARY);
			}
			default:
				return static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_NULL);
		}
	}

	//The probe sizes the buffer and ExpectedBufferLengthHandler swallows the recoverable outcomes
	//(insufficient buffer, absent registry property); a genuine failure still propagates. Registry
	//property codes are REG_* values and cast directly to RegPropertyType.
	RegProperty DeviceInfo::GetRegistryProperty(unsigned long propertyCode) const
	{
		RegProperty result;
		if (m_list == nullptr)
		{
			return result;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_list->ptr()), m_index, devInfoData))
		{
			return result;
		}
		DWORD propertyRegDataType = 0;
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDeviceRegistryPropertyW(
				static_cast<HDEVINFO>(m_list->ptr()), &devInfoData,
				static_cast<DWORD>(propertyCode), &propertyRegDataType,
				nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			//The registry property is not present on this device: RegNone.
			return result;
		}
		std::vector<uint8_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupDiGetDeviceRegistryPropertyW(
			static_cast<HDEVINFO>(m_list->ptr()), &devInfoData,
			static_cast<DWORD>(propertyCode), &propertyRegDataType,
			buffer.data(), requiredSize, &requiredSize))
		{
			DecodeRegProperty(result, static_cast<qor::platform::win::RegPropertyType>(propertyRegDataType), buffer, requiredSize);
		}
		return result;
	}

	//The registry setter takes no type parameter - the encoded DEVPROPTYPE is unused - and a failed
	//set is a genuine error, so no handler is pushed; the api_layer's CheckReturn surfaces it.
	bool DeviceInfo::SetRegistryProperty(unsigned long propertyCode, const RegProperty& property)
	{
		if (m_list == nullptr)
		{
			return false;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_list->ptr()), m_index, devInfoData))
		{
			return false;
		}
		std::vector<uint8_t> buffer;
		EncodeRegProperty(property, buffer);
		return qor::win::api::SetupApi::SetupDiSetDeviceRegistryPropertyW(
			static_cast<HDEVINFO>(m_list->ptr()), &devInfoData,
			static_cast<DWORD>(propertyCode), buffer.data(),
			static_cast<DWORD>(buffer.size())) != FALSE;
	}

	//RequiredSize for SetupDiGetDeviceInstanceIdW is in characters, not bytes; the read buffer is
	//sized accordingly and the result is a clean wide string without the NUL terminator.
	std::wstring DeviceInfo::InstanceId() const
	{
		if (m_list == nullptr)
		{
			return std::wstring();
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_list->ptr()), m_index, devInfoData))
		{
			return std::wstring();
		}
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDeviceInstanceIdW(
				static_cast<HDEVINFO>(m_list->ptr()), &devInfoData, nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			return std::wstring();
		}
		std::vector<wchar_t> buffer(requiredSize + 1, L'\0');
		if (qor::win::api::SetupApi::SetupDiGetDeviceInstanceIdW(
			static_cast<HDEVINFO>(m_list->ptr()), &devInfoData,
			buffer.data(), requiredSize + 1, &requiredSize))
		{
			return std::wstring(buffer.data());
		}
		return std::wstring();
	}

	//Two-pass: the probe (null array, zero count) reports RequiredPropertyKeyCount under
	//ExpectedBufferLengthHandler, then the array is allocated at that count and filled.
	std::vector<qor::platform::win::DevPropKey> DeviceInfo::GetPropertyKeys()
	{
		std::vector<qor::platform::win::DevPropKey> keys;
		if (m_list == nullptr)
		{
			return keys;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_list->ptr()), m_index, devInfoData))
		{
			return keys;
		}
		DWORD requiredCount = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDevicePropertyKeys(
				static_cast<HDEVINFO>(m_list->ptr()), &devInfoData, nullptr, 0, &requiredCount, 0);
		}
		if (requiredCount == 0)
		{
			return keys;
		}
		std::vector<::DEVPROPKEY> nativeKeys(requiredCount);
		if (qor::win::api::SetupApi::SetupDiGetDevicePropertyKeys(
			static_cast<HDEVINFO>(m_list->ptr()), &devInfoData,
			nativeKeys.data(), requiredCount, &requiredCount, 0))
		{
			keys.reserve(requiredCount);
			for (DWORD i = 0; i < requiredCount; ++i)
			{
				keys.push_back(ToPortableDevPropKey(nativeKeys[i]));
			}
		}
		return keys;
	}

	//The probe sizes the buffer under ExpectedBufferLengthHandler, which also swallows
	//ERROR_NOT_FOUND for a key the device does not carry; requiredSize stays 0 -> RegNone.
	//DEVPROPTYPE numbering differs from REG_* numbering, so the type is mapped before decoding.
	RegProperty DeviceInfo::GetProperty(const qor::platform::win::DevPropKey& key) const
	{
		RegProperty result;
		if (m_list == nullptr)
		{
			return result;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_list->ptr()), m_index, devInfoData))
		{
			return result;
		}
		::DEVPROPKEY nativeKey = ToNativeDevPropKey(key);
		::DEVPROPTYPE propertyType = 0;
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDevicePropertyW(
				static_cast<HDEVINFO>(m_list->ptr()), &devInfoData, &nativeKey,
				&propertyType, nullptr, 0, &requiredSize, 0);
		}
		if (requiredSize == 0)
		{
			//The device property key is not present: RegNone.
			return result;
		}
		std::vector<uint8_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupDiGetDevicePropertyW(
			static_cast<HDEVINFO>(m_list->ptr()), &devInfoData, &nativeKey,
			&propertyType, buffer.data(), requiredSize, &requiredSize, 0))
		{
			DecodeRegProperty(result, MapDevPropTypeToRegType(propertyType), buffer, requiredSize);
		}
		return result;
	}

	//The setter takes the encoded DEVPROPTYPE explicitly; a failed set is a genuine error, so no
	//handler is pushed and the api_layer's CheckReturn surfaces it.
	bool DeviceInfo::SetProperty(const qor::platform::win::DevPropKey& key, const RegProperty& property, unsigned long flags)
	{
		if (m_list == nullptr)
		{
			return false;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_list->ptr()), m_index, devInfoData))
		{
			return false;
		}
		::DEVPROPKEY nativeKey = ToNativeDevPropKey(key);
		std::vector<uint8_t> buffer;
		::DEVPROPTYPE propertyType = EncodeRegProperty(property, buffer);
		return qor::win::api::SetupApi::SetupDiSetDevicePropertyW(
			static_cast<HDEVINFO>(m_list->ptr()), &devInfoData, &nativeKey,
			propertyType, buffer.data(), static_cast<DWORD>(buffer.size()),
			static_cast<DWORD>(flags)) != FALSE;
	}

	//The native handle fields cross as void* (review 3.9 defers the portable typing); a failed read folds to a zeroed params value.
	qor::platform::win::DeviceInstallParams DeviceInfo::GetInstallParams() const
	{
		qor::platform::win::DeviceInstallParams params{};
		if (m_list == nullptr)
		{
			return params;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_list->ptr()), m_index, devInfoData))
		{
			return params;
		}
		::SP_DEVINSTALL_PARAMS_W installParams{};
		installParams.cbSize = sizeof(::SP_DEVINSTALL_PARAMS_W);
		if (qor::win::api::SetupApi::SetupDiGetDeviceInstallParamsW(
			static_cast<HDEVINFO>(m_list->ptr()), &devInfoData, &installParams))
		{
			params.Flags = installParams.Flags;
			params.FlagsEx = installParams.FlagsEx;
			params.hwndParent = static_cast<void*>(installParams.hwndParent);
			params.InstallMsgHandler = reinterpret_cast<void*>(installParams.InstallMsgHandler);
			params.InstallMsgHandlerContext = installParams.InstallMsgHandlerContext;
			params.FileQueue = static_cast<void*>(installParams.FileQueue);
			params.ClassInstallReserved = installParams.ClassInstallReserved;
			params.Reserved = installParams.Reserved;
			std::copy(installParams.DriverPath, installParams.DriverPath + qor::platform::win::MaxPathName, params.DriverPath);
		}
		return params;
	}

	//The mirror's void* handle fields pass through to the native HWND/callback/queue handles; a failed set returns false.
	bool DeviceInfo::SetInstallParams(const qor::platform::win::DeviceInstallParams& params)
	{
		if (m_list == nullptr)
		{
			return false;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_list->ptr()), m_index, devInfoData))
		{
			return false;
		}
		::SP_DEVINSTALL_PARAMS_W installParams{};
		installParams.cbSize = sizeof(::SP_DEVINSTALL_PARAMS_W);
		installParams.Flags = params.Flags;
		installParams.FlagsEx = params.FlagsEx;
		installParams.hwndParent = static_cast<::HWND>(params.hwndParent);
		installParams.InstallMsgHandler = reinterpret_cast<::PSP_FILE_CALLBACK>(params.InstallMsgHandler);
		installParams.InstallMsgHandlerContext = static_cast<::PVOID>(params.InstallMsgHandlerContext);
		installParams.FileQueue = static_cast<::HSPFILEQ>(params.FileQueue);
		installParams.ClassInstallReserved = params.ClassInstallReserved;
		installParams.Reserved = params.Reserved;
		std::copy(params.DriverPath, params.DriverPath + qor::platform::win::MaxPathName, installParams.DriverPath);
		return qor::win::api::SetupApi::SetupDiSetDeviceInstallParamsW(
			static_cast<HDEVINFO>(m_list->ptr()), &devInfoData, &installParams) != FALSE;
	}

}}}}//qor::io::win::devices