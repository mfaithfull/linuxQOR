// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/driverinfo.md

#include "src/configuration/configuration.h"

#include <chrono>

#include "driverinfo.h"
#include "deviceinfolist.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//Shared re-enumerate step for the value accessors: rebuild the native driver element at the
	//descriptor's (device, driver) index pair. The install-param methods keep their own inline form.
	static bool EnumDriverInfoDataAt(HDEVINFO deviceInfoSet, size_t deviceIndex, size_t driverIndex, ::SP_DRVINFO_DATA_V2_W& driverInfoData)
	{
		::SP_DEVINFO_DATA devInfoData{};
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(
			deviceInfoSet, static_cast<DWORD>(deviceIndex), &devInfoData))
		{
			return false;
		}
		driverInfoData.cbSize = sizeof(::SP_DRVINFO_DATA_V2_W);
		return qor::win::api::SetupApi::SetupDiEnumDriverInfoW(
			deviceInfoSet, &devInfoData, static_cast<DWORD>(qor::platform::win::NoDriver),
			static_cast<DWORD>(driverIndex), &driverInfoData) != FALSE;
	}

	//FILETIME counts 100ns ticks since 1601-01-01 UTC; system_clock's epoch is 1970-01-01 UTC, 11644473600s later.
	//Subtracting that offset and casting to system_clock's period is exact integer arithmetic, so 100ns precision survives.
	static std::chrono::system_clock::time_point ToSystemClockTime(const FILETIME& fileTime)
	{
		using filetime_duration = std::chrono::duration<long long, std::ratio<1, 10000000>>;
		constexpr std::chrono::seconds nt_to_unix_epoch{-11644473600LL};
		const long long ticks = (static_cast<long long>(fileTime.dwHighDateTime) << 32) | fileTime.dwLowDateTime;
		return std::chrono::system_clock::time_point{
			std::chrono::duration_cast<std::chrono::system_clock::duration>(filetime_duration{ticks} + nt_to_unix_epoch)};
	}

	std::wstring DriverInfo::Provider() const
	{
		if (m_list == nullptr)
		{
			return std::wstring();
		}
		::SP_DRVINFO_DATA_V2_W driverInfoData{};
		if (!EnumDriverInfoDataAt(static_cast<HDEVINFO>(m_list->ptr()), m_deviceIndex, m_driverIndex, driverInfoData))
		{
			return std::wstring();
		}
		return std::wstring(driverInfoData.ProviderName);
	}

	std::chrono::system_clock::time_point DriverInfo::DriverDate() const
	{
		if (m_list == nullptr)
		{
			return std::chrono::system_clock::time_point{};
		}
		::SP_DRVINFO_DATA_V2_W driverInfoData{};
		if (!EnumDriverInfoDataAt(static_cast<HDEVINFO>(m_list->ptr()), m_deviceIndex, m_driverIndex, driverInfoData))
		{
			return std::chrono::system_clock::time_point{};
		}
		return ToSystemClockTime(driverInfoData.DriverDate);
	}

	std::wstring DriverInfo::Description() const
	{
		if (m_list == nullptr)
		{
			return std::wstring();
		}
		::SP_DRVINFO_DATA_V2_W driverInfoData{};
		if (!EnumDriverInfoDataAt(static_cast<HDEVINFO>(m_list->ptr()), m_deviceIndex, m_driverIndex, driverInfoData))
		{
			return std::wstring();
		}
		return std::wstring(driverInfoData.Description);
	}

	qor::GUID DriverInfo::ClassGuid() const
	{
		if (m_list == nullptr)
		{
			return qor::null_guid;
		}
		::SP_DEVINFO_DATA devInfoData{};
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (qor::win::api::SetupApi::SetupDiEnumDeviceInfo(
			static_cast<HDEVINFO>(m_list->ptr()), static_cast<DWORD>(m_deviceIndex), &devInfoData))
		{
			//::GUID and qor::GUID are field-for-field identical layout.
			return *reinterpret_cast<const qor::GUID*>(&devInfoData.ClassGuid);
		}
		return qor::null_guid;
	}

	//Delegates to the list's GetDriverInfoDetail: the descriptor holds no native struct, so the
	//detail is rebuilt by the list re-enumerating the (device, driver) pair it was given.
	qor::platform::win::DriverInfoDetail DriverInfo::GetDetail() const
	{
		if (m_list == nullptr)
		{
			qor::platform::win::DriverInfoDetail detail{};
			detail.cbSize = sizeof(detail);
			return detail;
		}
		DeviceInfo device(*m_list, m_deviceIndex);
		return m_list->GetDriverInfoDetail(device, *this);
	}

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