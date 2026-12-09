// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinfolist.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINFOLIST
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINFOLIST

#include <cstddef>
#include <string>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/qor/memory/reference/reference.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/common/structures.h"
#include "regkey.h"
#include "deviceinfo.h"
#include "deviceinterface.h"

namespace qor { namespace platform { namespace win { class Window; } } }

namespace qor { namespace io { namespace win { namespace devices {

	class qor_pp_module_interface(QOR_WINDOWSDEVICES) DeviceInfoList
	{
	public:

		DeviceInfoList();
		DeviceInfoList(const qor::GUID& classGuid, const std::wstring& machineName);

		static DeviceInfoList GetClassDevs(const qor::GUID* classGuid, const std::wstring* enumerator, qor::platform::win::DeviceScanFlags flags, const std::wstring* machineName, qor::ref_of<qor::platform::win::Window>::type owner = {});

		size_t DeviceCount();

		DeviceInfo At(size_t index);

		DeviceInterface EnumInterface(const DeviceInfo& device, const qor::GUID& interfaceClassGuid, size_t index);

		DeviceInterface OpenInterface(const std::wstring& devicePath, qor::platform::win::DeviceInterfaceOpenFlags flags);

		DeviceInterface CreateInterface(const DeviceInfo& device, const qor::GUID& interfaceClassGuid, const std::wstring& referenceString, unsigned long flags);

		bool RemoveInterface(const DeviceInterface& descriptor);

		bool DeleteInterfaceData(const DeviceInterface& descriptor);

		bool InstallDeviceInterfaces(const DeviceInfo& device);

		RegKey CreateDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType);

		RegKey OpenDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType, unsigned long access);

		bool DeleteDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType);

		qor::GUID ListClass();

		qor::platform::win::DeviceInfoListDetail Detail();

		DeviceInfo CreateDevice(const std::wstring& name, const qor::GUID& classGuid, const std::wstring& description, qor::platform::win::DeviceCreateFlags flags, qor::ref_of<qor::platform::win::Window>::type owner = {});
		DeviceInfo OpenDevice(const std::wstring& instanceId, qor::platform::win::DeviceOpenFlags flags, qor::ref_of<qor::platform::win::Window>::type owner = {});
		DeviceInfo FindByInstanceId(const std::wstring& instanceId);
		bool DeleteDevice(DeviceInfo& device);
		bool RegisterDevice(DeviceInfo& device, qor::platform::win::DeviceRegisterFlags flags);
		bool CancelDriverInfoSearch();

		DeviceInfoList(const DeviceInfoList&) = delete;
		DeviceInfoList& operator=(const DeviceInfoList&) = delete;

		DeviceInfoList(DeviceInfoList&& src) noexcept;
		DeviceInfoList& operator=(DeviceInfoList&& src) noexcept;

		~DeviceInfoList();

		void* Detach();

		operator bool() const;
		bool IsNull() const;

		void* ptr() const
		{
			return m_handle.ptr();
		}

		void** pptr()
		{
			return m_handle.pptr();
		}

	private:

		explicit DeviceInfoList(void* h);

		qor::platform::win::PrimitiveHandle m_handle;
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINFOLIST