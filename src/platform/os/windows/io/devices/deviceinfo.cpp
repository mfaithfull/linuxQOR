// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinfo.md

#include "src/configuration/configuration.h"

#include "deviceinfo.h"
#include "deviceinfolist.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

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

}}}}//qor::io::win::devices