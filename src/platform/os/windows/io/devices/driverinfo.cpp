// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/driverinfo.md

#include "src/configuration/configuration.h"

#include "driverinfo.h"
#include "deviceinfolist.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	qor::platform::win::DriverInstallParams DriverInfo::GetInstallParams() const
	{
		qor::platform::win::DriverInstallParams params{};
		if (m_list == nullptr)
		{
			return params;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData{};
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(
			deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return params;
		}
		::SP_DRVINFO_DATA_V2_W driverInfoData{};
		driverInfoData.cbSize = sizeof(::SP_DRVINFO_DATA_V2_W);
		if (!qor::win::api::SetupApi::SetupDiEnumDriverInfoW(
			deviceInfoSet, &devInfoData, static_cast<DWORD>(qor::platform::win::NoDriver),
			static_cast<DWORD>(m_driverIndex), &driverInfoData))
		{
			return params;
		}
		::SP_DRVINSTALL_PARAMS driverParams{};
		driverParams.cbSize = sizeof(::SP_DRVINSTALL_PARAMS);
		if (qor::win::api::SetupApi::SetupDiGetDriverInstallParamsW(
			deviceInfoSet, &devInfoData, &driverInfoData, &driverParams))
		{
			params.Rank = driverParams.Rank;
			params.Flags = driverParams.Flags;
			params.PrivateData = driverParams.PrivateData;
			params.Reserved = driverParams.Reserved;
		}
		return params;
	}

	bool DriverInfo::SetInstallParams(const qor::platform::win::DriverInstallParams& params)
	{
		if (m_list == nullptr)
		{
			return false;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_list->ptr());
		::SP_DEVINFO_DATA devInfoData{};
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(
			deviceInfoSet, static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			return false;
		}
		::SP_DRVINFO_DATA_V2_W driverInfoData{};
		driverInfoData.cbSize = sizeof(::SP_DRVINFO_DATA_V2_W);
		if (!qor::win::api::SetupApi::SetupDiEnumDriverInfoW(
			deviceInfoSet, &devInfoData, static_cast<DWORD>(qor::platform::win::NoDriver),
			static_cast<DWORD>(m_driverIndex), &driverInfoData))
		{
			return false;
		}
		::SP_DRVINSTALL_PARAMS driverParams{};
		driverParams.cbSize = sizeof(::SP_DRVINSTALL_PARAMS);
		driverParams.Rank = params.Rank;
		driverParams.Flags = params.Flags;
		driverParams.PrivateData = params.PrivateData;
		driverParams.Reserved = params.Reserved;
		return qor::win::api::SetupApi::SetupDiSetDriverInstallParamsW(
			deviceInfoSet, &devInfoData, &driverInfoData, &driverParams) != FALSE;
	}

}}}} //qor::io::win::devices