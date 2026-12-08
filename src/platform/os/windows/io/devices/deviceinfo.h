// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinfo.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINFO
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINFO

#include <cstddef>
#include <string>
#include <vector>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"
#include "src/platform/os/windows/common/structures.h"
#include "types.h"

namespace qor { namespace io { namespace win { namespace devices {

	class DeviceInfoList;

    class ExpectedBufferLengthHandler : public qor::IssueHandler<qor::ErrorBase>
    {
    public:

        virtual bool Handle(const qor::ErrorBase& error);

    };

	//Non-owning descriptor of one device node; the native struct it was returned with
	//is kept by the owning list's .cpp, and this descriptor holds the index into it.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) DeviceInfo
	{
	public:

		DeviceInfo() : m_list(nullptr), m_index(0)
		{
		}

		DeviceInfo(DeviceInfoList& list, size_t index) : m_list(&list), m_index(index)
		{
		}

		bool IsNull() const
		{
			return m_list == nullptr;
		}

		size_t Index() const
		{
			return m_index;
		}

		qor::GUID ClassGuid() const;
		std::wstring InstanceId() const;
		std::wstring Description() const;

		RegProperty GetProperty(const qor::platform::win::DevPropKey& key) const;
		bool SetProperty(const qor::platform::win::DevPropKey& key, const RegProperty& property, unsigned long flags);
		std::vector<qor::platform::win::DevPropKey> GetPropertyKeys();
		RegProperty GetRegistryProperty(unsigned long propertyCode) const;
		bool SetRegistryProperty(unsigned long propertyCode, const RegProperty& property);
		RegProperty GetCustomProperty(const std::wstring& name) const;

		qor::platform::win::DeviceInstallParams GetInstallParams() const;
		bool SetInstallParams(const qor::platform::win::DeviceInstallParams& params);

	private:

		DeviceInfoList* m_list;
		size_t m_index;
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINFO