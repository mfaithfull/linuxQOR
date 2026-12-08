// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinfolist.md

#include "src/configuration/configuration.h"

#include <string>

#include "deviceinfolist.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//The AW-bound setup.h members declare PCSTR buffers while qor_pp_unicode binds their
	//*W exports, so the wide bytes are handed over as-is.
	static PCSTR WideSetupParam(const std::wstring* text)
	{
		if (text == nullptr || text->empty())
		{
			return nullptr;
		}
		return reinterpret_cast<PCSTR>(text->c_str());
	}

	template <typename T>
	static void InitCbSize(T& data)
	{
		data.cbSize = sizeof(T);
	}

	DeviceInfoList::DeviceInfoList()
		: m_handle(qor::win::api::SetupApi::SetupDiCreateDeviceInfoListEx(nullptr, nullptr, nullptr, nullptr))
	{
	}

	DeviceInfoList::DeviceInfoList(const qor::GUID& classGuid, const std::wstring& machineName)
		: m_handle(qor::win::api::SetupApi::SetupDiCreateDeviceInfoListEx(
			reinterpret_cast<const ::GUID*>(&classGuid), nullptr,
			WideSetupParam(&machineName), nullptr))
	{
	}

	DeviceInfoList::DeviceInfoList(void* h)
		: m_handle(h)
	{
	}

	DeviceInfoList::DeviceInfoList(DeviceInfoList&& src) noexcept
		: m_handle(src.m_handle.ptr())
	{
		*src.m_handle.pptr() = nullptr;
	}

	DeviceInfoList& DeviceInfoList::operator=(DeviceInfoList&& src) noexcept
	{
		if (this != &src)
		{
			void* released = Detach();
			if (released != nullptr)
			{
				qor::win::api::SetupApi::SetupDiDestroyDeviceInfoList(static_cast<HDEVINFO>(released));
			}
			*m_handle.pptr() = *src.m_handle.pptr();
			*src.m_handle.pptr() = nullptr;
		}
		return *this;
	}

	//Detach first, then close: the handle is cleared before the close call, so a
	//SetupDiDestroyDeviceInfoList that raises cannot leave a non-null handle behind.
	DeviceInfoList::~DeviceInfoList()
	{
		void* released = Detach();
		if (released != nullptr)
		{
			qor::win::api::SetupApi::SetupDiDestroyDeviceInfoList(static_cast<HDEVINFO>(released));
		}
	}

	DeviceInfoList DeviceInfoList::GetClassDevs(const qor::GUID* classGuid, const std::wstring* enumerator, qor::platform::win::DeviceScanFlags flags, const std::wstring* machineName)
	{
		return DeviceInfoList(qor::win::api::SetupApi::SetupDiGetClassDevsEx(
			reinterpret_cast<const ::GUID*>(classGuid), WideSetupParam(enumerator),
			nullptr, static_cast<DWORD>(flags), nullptr,
			WideSetupParam(machineName), nullptr));
	}

	void* DeviceInfoList::Detach()
	{
		void* h = m_handle.ptr();
		*m_handle.pptr() = nullptr;
		return h;
	}

	DeviceInfoList::operator bool() const
	{
		return m_handle.ptr() != nullptr;
	}

	bool DeviceInfoList::IsNull() const
	{
		return m_handle.ptr() == nullptr;
	}

}}}}//qor::io::win::devices