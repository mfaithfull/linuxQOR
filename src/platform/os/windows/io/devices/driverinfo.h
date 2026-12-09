// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/driverinfo.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_DRIVERINFO
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_DRIVERINFO

#include <chrono>
#include <cstddef>
#include <string>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/platform/os/windows/common/structures.h"

namespace qor { namespace io { namespace win { namespace devices {

	class DeviceInfoList;

	//Non-owning descriptor of one driver candidate or the selected driver of a device;
	//the native struct it was returned with is kept by the owning list's .cpp.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) DriverInfo
	{
	public:

		DriverInfo() : m_list(nullptr), m_deviceIndex(0), m_driverIndex(0)
		{
		}

		DriverInfo(DeviceInfoList& list, size_t deviceIndex, size_t driverIndex) : m_list(&list), m_deviceIndex(deviceIndex), m_driverIndex(driverIndex)
		{
		}

		bool IsNull() const
		{
			return m_list == nullptr;
		}

		size_t DeviceIndex() const
		{
			return m_deviceIndex;
		}

		size_t DriverIndex() const
		{
			return m_driverIndex;
		}

		std::wstring Provider() const;
		std::chrono::system_clock::time_point DriverDate() const;
		std::wstring Description() const;

		qor::GUID ClassGuid() const;
		qor::platform::win::DriverInfoDetail GetDetail() const;

		qor::platform::win::DriverInstallParams GetInstallParams() const;
		bool SetInstallParams(const qor::platform::win::DriverInstallParams& params);

	private:

		DeviceInfoList* m_list;
		size_t m_deviceIndex;
		size_t m_driverIndex;
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_DRIVERINFO