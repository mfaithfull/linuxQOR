// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinfolist.md

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "deviceinfolist.h"
#include "src/platform/os/windows/ui/gui/window.h"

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
		data.cbSize = static_cast<decltype(data.cbSize)>(sizeof(T));
	}

	//SetupDiEnumDeviceInfo returns FALSE past the last element - a normal enumeration stop, not an
	//error - and the api_layer returns the raw BOOL for it, so this is a clean false with no issue
	//raised. This is the enumeration stop At, DeviceCount and EnumInterface share.
	static bool EnumDeviceInfoAt(HDEVINFO deviceInfoSet, size_t index, ::SP_DEVINFO_DATA& devInfoData)
	{
		InitCbSize(devInfoData);
		return qor::win::api::SetupApi::SetupDiEnumDeviceInfo(deviceInfoSet, static_cast<DWORD>(index), &devInfoData) != FALSE;
	}

	//SetupDiEnumDeviceInterfaces returns FALSE past the last interface - a normal enumeration stop,
	//not an error - and the api_layer returns the raw BOOL for it. This is the enumeration stop
	//EnumInterface and OpenInterface share.
	static bool EnumInterfaceAt(HDEVINFO deviceInfoSet, ::PSP_DEVINFO_DATA devInfoData, const ::GUID* interfaceClassGuid, size_t index, ::SP_DEVICE_INTERFACE_DATA& interfaceData)
	{
		InitCbSize(interfaceData);
		return qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(deviceInfoSet, devInfoData, interfaceClassGuid, static_cast<DWORD>(index), &interfaceData) != FALSE;
	}

	DeviceInfoList::DeviceInfoList()
		: m_handle(qor::win::api::SetupApi::SetupDiCreateDeviceInfoList(nullptr, nullptr))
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

	DeviceInfoList DeviceInfoList::GetClassDevs(const qor::GUID* classGuid, const std::wstring* enumerator, qor::platform::win::DeviceScanFlags flags, const std::wstring* machineName, qor::ref_of<qor::platform::win::Window>::type owner)
	{
		::HWND hwndParent = nullptr;
		if (owner.IsNotNull())
		{
			hwndParent = static_cast<::HWND>(owner->GetHandle().ptr());
		}
		return DeviceInfoList(qor::win::api::SetupApi::SetupDiGetClassDevsEx(
			reinterpret_cast<const ::GUID*>(classGuid), WideSetupParam(enumerator),
			hwndParent, static_cast<DWORD>(flags), nullptr,
			WideSetupParam(machineName), nullptr));
	}

	size_t DeviceInfoList::DeviceCount()
	{
		size_t count = 0;
		::SP_DEVINFO_DATA devInfoData;
		while (EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), count, devInfoData))
		{
			++count;
		}
		return count;
	}

	DeviceInfo DeviceInfoList::At(size_t index)
	{
		::SP_DEVINFO_DATA devInfoData;
		if (EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), index, devInfoData))
		{
			return DeviceInfo(*this, index);
		}
		return DeviceInfo();
	}

	DeviceInterface DeviceInfoList::EnumInterface(const DeviceInfo& device, const qor::GUID& interfaceClassGuid, size_t index)
	{
		if (device.IsNull())
		{
			return DeviceInterface();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return DeviceInterface();
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		//::GUID and qor::GUID are field-for-field identical layout.
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&interfaceClassGuid);
		//SetupDiEnumDeviceInterfaces returns FALSE past the last interface - a normal enumeration
		//stop - and the api_layer returns the raw BOOL for it, so this is a clean null with no issue.
		if (EnumInterfaceAt(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, index, interfaceData))
		{
			return DeviceInterface(*this, device.Index(), index, interfaceClassGuid);
		}
		return DeviceInterface();
	}

	//Reads the device path of one interface via SetupDiGetDeviceInterfaceDetailW using the
	//two-pass RequiredSize retry pattern, so OpenInterface can match a path back to its
	//(device, interface) index pair.
	static bool InterfacePathAt(HDEVINFO deviceInfoSet, ::PSP_DEVINFO_DATA devInfoData, ::PSP_DEVICE_INTERFACE_DATA interfaceData, std::wstring& path)
	{
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDeviceInterfaceDetailW(deviceInfoSet, interfaceData, nullptr, 0, &requiredSize, nullptr);
		}
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<uint8_t> buffer(requiredSize, 0);
		auto* detailData = reinterpret_cast<::SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buffer.data());
		detailData->cbSize = sizeof(::SP_DEVICE_INTERFACE_DETAIL_DATA_W);
		if (!qor::win::api::SetupApi::SetupDiGetDeviceInterfaceDetailW(deviceInfoSet, interfaceData, detailData, requiredSize, &requiredSize, nullptr))
		{
			return false;
		}
		size_t chars = (requiredSize - sizeof(DWORD)) / sizeof(wchar_t);
		if (chars == 0 || chars >= static_cast<size_t>(qor::platform::win::MaxDevicePathLen))
		{
			return false;
		}
		path.assign(reinterpret_cast<wchar_t*>(detailData->DevicePath), chars);
		return true;
	}

	//SetupDiOpenDeviceInterfaceW: A/W pairs collapse to wide-only (root Context). The descriptor
	//holds only the owning list and the (device, interface) index pair, and the opened struct
	//carries no device handle to match on, so the indices are resolved by re-enumerating the
	//list's own handle and comparing each interface's device path against the one opened.
	//A failed BOOL folds into a null DeviceInterface; no throw.
	DeviceInterface DeviceInfoList::OpenInterface(const std::wstring& devicePath, qor::platform::win::DeviceInterfaceOpenFlags flags)
	{
		::SP_DEVICE_INTERFACE_DATA interfaceData{};
		InitCbSize(interfaceData);
		if (qor::win::api::SetupApi::SetupDiOpenDeviceInterfaceW(
			static_cast<HDEVINFO>(m_handle.ptr()), devicePath.c_str(),
			static_cast<DWORD>(flags), &interfaceData))
		{
			HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
			//::GUID and qor::GUID are field-for-field identical layout.
			::GUID nativeInterfaceClassGuid = interfaceData.InterfaceClassGuid;
			size_t deviceIndex = 0;
			::SP_DEVINFO_DATA devInfoData;
			while (EnumDeviceInfoAt(deviceInfoSet, deviceIndex, devInfoData))
			{
				::SP_DEVICE_INTERFACE_DATA enumInterfaceData;
				size_t interfaceIndex = 0;
				while (EnumInterfaceAt(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, interfaceIndex, enumInterfaceData))
				{
					std::wstring candidatePath;
					if (InterfacePathAt(deviceInfoSet, &devInfoData, &enumInterfaceData, candidatePath) && candidatePath == devicePath)
					{
						return DeviceInterface(*this, deviceIndex, interfaceIndex, *reinterpret_cast<const qor::GUID*>(&enumInterfaceData.InterfaceClassGuid));
					}
					++interfaceIndex;
				}
				++deviceIndex;
			}
		}
		return DeviceInterface();
	}

	//SetupDiCreateDeviceInterfaceW: A/W pairs collapse to wide-only (root Context). The created
	//interface appends to the device's interface list, so its index is the count taken before the
	//create call. The DIFF_* flags family has no phase-2 mirrored enum, so flags pass through as
	//unsigned long (D155 §1). A failed BOOL folds into a null DeviceInterface; no throw.
	DeviceInterface DeviceInfoList::CreateInterface(const DeviceInfo& device, const qor::GUID& interfaceClassGuid, const std::wstring& referenceString, unsigned long flags)
	{
		if (device.IsNull())
		{
			return DeviceInterface();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return DeviceInterface();
		}
		//::GUID and qor::GUID are field-for-field identical layout.
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&interfaceClassGuid);
		//Count the device's existing interfaces: the created interface appends at this index.
		size_t interfaceIndex = 0;
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		while (EnumInterfaceAt(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, interfaceIndex, interfaceData))
		{
			++interfaceIndex;
		}
		::SP_DEVICE_INTERFACE_DATA newInterfaceData;
		InitCbSize(newInterfaceData);
		if (qor::win::api::SetupApi::SetupDiCreateDeviceInterfaceW(
			deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid,
			referenceString.c_str(), static_cast<DWORD>(flags), &newInterfaceData))
		{
			return DeviceInterface(*this, device.Index(), interfaceIndex, interfaceClassGuid);
		}
		return DeviceInterface();
	}

	//SetupDiRemoveDeviceInterface: the list-side verb over the descriptor's (device, interface)
	//index pair. A failed BOOL folds into false; no throw.
	bool DeviceInfoList::RemoveInterface(const DeviceInterface& descriptor)
	{
		if (descriptor.IsNull())
		{
			return false;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, descriptor.m_deviceIndex, devInfoData))
		{
			return false;
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		//::GUID and qor::GUID are field-for-field identical layout.
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&descriptor.m_interfaceClassGuid);
		if (!EnumInterfaceAt(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, descriptor.m_interfaceIndex, interfaceData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiRemoveDeviceInterface(deviceInfoSet, &interfaceData) != FALSE;
	}

	//SetupDiDeleteDeviceInterfaceData: removes the interface from the information set only, not
	//from the system. A failed BOOL folds into false; no throw.
	bool DeviceInfoList::DeleteInterfaceData(const DeviceInterface& descriptor)
	{
		if (descriptor.IsNull())
		{
			return false;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, descriptor.m_deviceIndex, devInfoData))
		{
			return false;
		}
		::SP_DEVICE_INTERFACE_DATA interfaceData;
		//::GUID and qor::GUID are field-for-field identical layout.
		::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&descriptor.m_interfaceClassGuid);
		if (!EnumInterfaceAt(deviceInfoSet, &devInfoData, &nativeInterfaceClassGuid, descriptor.m_interfaceIndex, interfaceData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiDeleteDeviceInterfaceData(deviceInfoSet, &interfaceData) != FALSE;
	}

	//SetupDiInstallDeviceInterfaces: installs all device interfaces of the device. A failed BOOL
	//folds into false; no throw.
	bool DeviceInfoList::InstallDeviceInterfaces(const DeviceInfo& device)
	{
		if (device.IsNull())
		{
			return false;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), device.Index(), devInfoData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiInstallDeviceInterfaces(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	//SetupDiCreateDevRegKeyW: A/W pairs collapse to wide-only (root Context). The INF handle and
	//section name are omitted from the signature and passed NULL internally (D155 §2). The scope/
	//hw-profile/key-type values pass through as unsigned long (D155 §1). A null HKEY folds into a
	//null RegKey; no throw.
	RegKey DeviceInfoList::CreateDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType)
	{
		if (device.IsNull())
		{
			return RegKey();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return RegKey();
		}
		HKEY hKey = qor::win::api::SetupApi::SetupDiCreateDevRegKeyW(
			deviceInfoSet, &devInfoData, static_cast<DWORD>(scope), static_cast<DWORD>(hwProfile),
			static_cast<DWORD>(keyType), nullptr, nullptr);
		return RegKey(hKey);
	}

	//SetupDiOpenDevRegKey: opens the device's registry key - a D151-legal read with KEY_READ. The
	//scope/hw-profile/key-type values pass through as unsigned long (D155 §1). A null HKEY folds
	//into a null RegKey; no throw.
	RegKey DeviceInfoList::OpenDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType, unsigned long access)
	{
		if (device.IsNull())
		{
			return RegKey();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return RegKey();
		}
		HKEY hKey = qor::win::api::SetupApi::SetupDiOpenDevRegKey(
			deviceInfoSet, &devInfoData, static_cast<DWORD>(scope), static_cast<DWORD>(hwProfile),
			static_cast<DWORD>(keyType), static_cast<REGSAM>(access));
		return RegKey(hKey);
	}

	//SetupDiDeleteDevRegKey: removes the device's registry key. The scope/hw-profile/key-type values
	//pass through as unsigned long (D155 §1). A failed BOOL folds into false; no throw.
	bool DeviceInfoList::DeleteDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType)
	{
		if (device.IsNull())
		{
			return false;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiDeleteDevRegKey(
			deviceInfoSet, &devInfoData, static_cast<DWORD>(scope), static_cast<DWORD>(hwProfile),
			static_cast<DWORD>(keyType)) != FALSE;
	}

	qor::GUID DeviceInfoList::ListClass()
	{
		::GUID classGuid;
		if (qor::win::api::SetupApi::SetupDiGetDeviceInfoListClass(
			static_cast<HDEVINFO>(m_handle.ptr()), &classGuid))
		{
			return *reinterpret_cast<const qor::GUID*>(&classGuid);
		}
		return qor::null_guid;
	}

	qor::platform::win::DeviceInfoListDetail DeviceInfoList::Detail()
	{
		qor::platform::win::DeviceInfoListDetail detail{};
		detail.cbSize = sizeof(detail);
		::SP_DEVINFO_LIST_DETAIL_DATA_W detailData{};
		InitCbSize(detailData);
		if (qor::win::api::SetupApi::SetupDiGetDeviceInfoListDetailW(
			static_cast<HDEVINFO>(m_handle.ptr()), &detailData))
		{
			detail.ClassGuid = *reinterpret_cast<const qor::GUID*>(&detailData.ClassGuid);
			detail.RemoteMachineHandle = detailData.RemoteMachineHandle;
			for (size_t i = 0; i < static_cast<size_t>(qor::platform::win::MaxMachineNameLen); ++i)
			{
				detail.RemoteMachineName[i] = detailData.RemoteMachineName[i];
			}
		}
		return detail;
	}

	DeviceInfo DeviceInfoList::CreateDevice(const std::wstring& name, const qor::GUID& classGuid, const std::wstring& description, qor::platform::win::DeviceCreateFlags flags, qor::ref_of<qor::platform::win::Window>::type owner)
	{
		::HWND hwndParent = nullptr;
		if (owner.IsNotNull())
		{
			hwndParent = static_cast<::HWND>(owner->GetHandle().ptr());
		}
		//::GUID and qor::GUID are field-for-field identical layout.
		::GUID nativeClassGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		::SP_DEVINFO_DATA devInfoData{};
		InitCbSize(devInfoData);
		if (qor::win::api::SetupApi::SetupDiCreateDeviceInfoW(
			static_cast<HDEVINFO>(m_handle.ptr()), name.c_str(), &nativeClassGuid,
			description.c_str(), hwndParent, static_cast<DWORD>(flags), &devInfoData))
		{
			//Find the index of the newly created device by enumerating.
			size_t index = 0;
			::SP_DEVINFO_DATA enumData;
			while (EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), index, enumData))
			{
				if (enumData.DevInst == devInfoData.DevInst &&
					enumData.ClassGuid.Data1 == devInfoData.ClassGuid.Data1 &&
					enumData.ClassGuid.Data2 == devInfoData.ClassGuid.Data2 &&
					enumData.ClassGuid.Data3 == devInfoData.ClassGuid.Data3 &&
					std::memcmp(enumData.ClassGuid.Data4, devInfoData.ClassGuid.Data4, 8) == 0)
				{
					return DeviceInfo(*this, index);
				}
				++index;
			}
		}
		return DeviceInfo();
	}

	DeviceInfo DeviceInfoList::OpenDevice(const std::wstring& instanceId, qor::platform::win::DeviceOpenFlags flags, qor::ref_of<qor::platform::win::Window>::type owner)
	{
		::HWND hwndParent = nullptr;
		if (owner.IsNotNull())
		{
			hwndParent = static_cast<::HWND>(owner->GetHandle().ptr());
		}
		::SP_DEVINFO_DATA devInfoData{};
		InitCbSize(devInfoData);
		if (qor::win::api::SetupApi::SetupDiOpenDeviceInfoW(
			static_cast<HDEVINFO>(m_handle.ptr()), instanceId.c_str(), hwndParent,
			static_cast<DWORD>(flags), &devInfoData))
		{
			//Find the index of the opened device by enumerating.
			size_t index = 0;
			::SP_DEVINFO_DATA enumData;
			while (EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), index, enumData))
			{
				if (enumData.DevInst == devInfoData.DevInst &&
					enumData.ClassGuid.Data1 == devInfoData.ClassGuid.Data1 &&
					enumData.ClassGuid.Data2 == devInfoData.ClassGuid.Data2 &&
					enumData.ClassGuid.Data3 == devInfoData.ClassGuid.Data3 &&
					std::memcmp(enumData.ClassGuid.Data4, devInfoData.ClassGuid.Data4, 8) == 0)
				{
					return DeviceInfo(*this, index);
				}
				++index;
			}
		}
		return DeviceInfo();
	}

	DeviceInfo DeviceInfoList::FindByInstanceId(const std::wstring& instanceId)
	{
		size_t index = 0;
		::SP_DEVINFO_DATA devInfoData;
		while (EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), index, devInfoData))
		{
			wchar_t buffer[256];
			DWORD requiredSize = 0;
			if (qor::win::api::SetupApi::SetupDiGetDeviceInstanceIdW(
				static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData, buffer,
				static_cast<DWORD>(sizeof(buffer)), &requiredSize))
			{
				if (instanceId == buffer)
				{
					return DeviceInfo(*this, index);
				}
			}
			++index;
		}
		return DeviceInfo();
	}

	bool DeviceInfoList::DeleteDevice(DeviceInfo& device)
	{
		if (device.IsNull())
		{
			return false;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), device.Index(), devInfoData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiDeleteDeviceInfo(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::RegisterDevice(DeviceInfo& device, qor::platform::win::DeviceRegisterFlags flags)
	{
		if (device.IsNull())
		{
			return false;
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), device.Index(), devInfoData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiRegisterDeviceInfo(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData,
			static_cast<DWORD>(flags), nullptr, nullptr, nullptr) != FALSE;
	}

	bool DeviceInfoList::CancelDriverInfoSearch()
	{
		return qor::win::api::SetupApi::SetupDiCancelDriverInfoSearch(
			static_cast<HDEVINFO>(m_handle.ptr())) != FALSE;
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