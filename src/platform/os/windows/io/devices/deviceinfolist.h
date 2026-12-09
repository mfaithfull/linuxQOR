// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinfolist.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINFOLIST
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINFOLIST

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/qor/memory/reference/reference.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/common/structures.h"
#include "regkey.h"
#include "deviceinfo.h"
#include "deviceinterface.h"
#include "driverinfo.h"

namespace qor { namespace platform { namespace win { class Window; } } }

namespace qor { namespace io { namespace win { namespace devices {

	class InfFile;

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

		//InfFile-taking overload of the create-dev-reg-key wrapper (D158 section 4 closes the D155
		//section 2 deferral): the INF handle and section name pass through instead of NULL.
		//Mutating - compile-verified only, never executed (D151).
		RegKey CreateDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType, const InfFile& inf, const std::wstring& infSectionName);

		RegKey OpenDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType, unsigned long access);

		bool DeleteDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType);

		qor::GUID ListClass();

		qor::platform::win::DeviceInfoListDetail Detail();

		DeviceInfo CreateDevice(const std::wstring& name, const qor::GUID& classGuid, const std::wstring& description, qor::platform::win::DeviceCreateFlags flags, qor::ref_of<qor::platform::win::Window>::type owner = {});
		DeviceInfo OpenDevice(const std::wstring& instanceId, qor::platform::win::DeviceOpenFlags flags, qor::ref_of<qor::platform::win::Window>::type owner = {});
		DeviceInfo FindByInstanceId(const std::wstring& instanceId);
		bool DeleteDevice(DeviceInfo& device);
		bool RegisterDevice(DeviceInfo& device, qor::platform::win::DeviceRegisterFlags flags);
		bool RegisterDevice(DeviceInfo& device, qor::platform::win::DeviceRegisterFlags flags, const std::function<bool(const DeviceInfo&, const DeviceInfo&)>& compare);
		bool CancelDriverInfoSearch();

		bool BuildDriverInfoList(DeviceInfo& device, qor::platform::win::DriverType type);
		bool DestroyDriverInfoList(DeviceInfo& device, qor::platform::win::DriverType type);
		DriverInfo EnumDriverInfo(const DeviceInfo& device, qor::platform::win::DriverType type, size_t index);
		qor::platform::win::DriverInfoDetail GetDriverInfoDetail(const DeviceInfo& device, const DriverInfo& driver);

		DriverInfo GetSelectedDriver(const DeviceInfo& device);
		void SetSelectedDriver(const DeviceInfo& device, const DriverInfo& driver);
		DeviceInfo GetSelectedDevice(const DeviceInfo& device);
		void SetSelectedDevice(const DeviceInfo& device);

		std::vector<unsigned char> GetClassInstallParams(const DeviceInfo& device, unsigned long installFunction);
		void SetClassInstallParams(const DeviceInfo& device, const std::vector<unsigned char>& classInstallParams);

		bool CallClassInstaller(unsigned long installFunction, const DeviceInfo& device);
		bool SelectDevice(const DeviceInfo& device);
		bool SelectBestCompatDrv(const DeviceInfo& device);
		bool InstallDevice(const DeviceInfo& device);
		bool InstallDriverFiles(const DeviceInfo& device);
		bool RegisterCoDeviceInstallers(const DeviceInfo& device);
		bool RemoveDevice(const DeviceInfo& device);
		bool UnremoveDevice(const DeviceInfo& device);
		bool RestartDevices(const DeviceInfo& device);
		bool ChangeState(const DeviceInfo& device);

		bool AskForOEMDisk(const DeviceInfo& device);
		bool SelectOEMDrv(qor::ref_of<qor::platform::win::Window>::type owner, const DeviceInfo& device);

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