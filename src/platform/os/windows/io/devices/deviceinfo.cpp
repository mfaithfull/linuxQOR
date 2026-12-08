// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinfo.md

#include "src/configuration/configuration.h"

#include <vector>

#include "deviceinfo.h"
#include "deviceinfolist.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {


	//SetupDiGetCustomDeviceProperty reports two outcomes this wrapper recovers from rather than
	//surfaces: ERROR_INSUFFICIENT_BUFFER, where RequiredSize holds the needed size and the read
	//is retried with a larger buffer, and ERROR_INVALID_DATA, which setupapi returns for a custom
	//property name that no device exposes (RequiredSize stays 0 and the read yields RegNone).
	//Any other failure - an invalid handle, access denied - is genuine and is left to propagate.
	bool ExpectedBufferLengthHandler::Handle(const qor::ErrorBase& error)
	{
		unsigned long winError = ::GetLastError();
		if(error.what().GetSeverity() != Severity::Continuable_Error)
		{
			return false;
		}
		if(winError == ERROR_INSUFFICIENT_BUFFER || winError == ERROR_INVALID_DATA)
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

}}}}//qor::io::win::devices