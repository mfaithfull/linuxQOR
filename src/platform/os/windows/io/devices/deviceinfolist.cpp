// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinfolist.md

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "bufferlengthhandler.h"
#include "deviceinfolist.h"
#include "inffile.h"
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
	//unsigned long (D155 Â§1). A failed BOOL folds into a null DeviceInterface; no throw.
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
	//section name are omitted from the signature and passed NULL internally (D155 Â§2). The scope/
	//hw-profile/key-type values pass through as unsigned long (D155 Â§1). A null HKEY folds into a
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

	//SetupDiCreateDevRegKeyW with the INF parameters restored (D158 section 4 closes the D155 section 2
	//deferral): the native HINF passes through the scaffold's portable native-handle accessor and the
	//section name goes straight into the W export as PCWSTR. A null InfFile folds into a null RegKey; no
	//throw. Creating is mutating - compile-verified only, never executed (D151).
	RegKey DeviceInfoList::CreateDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned long hwProfile, unsigned long keyType, const InfFile& inf, const std::wstring& infSectionName)
	{
		if (device.IsNull() || inf.IsNull())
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
			static_cast<DWORD>(keyType), static_cast<::HINF>(inf.nativeHandle()), infSectionName.c_str());
		return RegKey(hKey);
	}

	//SetupDiOpenDevRegKey: opens the device's registry key - a D151-legal read with KEY_READ. The
	//scope/hw-profile/key-type values pass through as unsigned long (D155 Â§1). A null HKEY folds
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
	//pass through as unsigned long (D155 Â§1). A failed BOOL folds into false; no throw.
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

	//SetupDiGetDeviceInstanceIdW reports RequiredSize in characters, so the two-pass probe sizes the
	//buffer per device and the read is bounded; an instance id longer than any fixed buffer would otherwise
	//be silently skipped.
	DeviceInfo DeviceInfoList::FindByInstanceId(const std::wstring& instanceId)
	{
		size_t index = 0;
		::SP_DEVINFO_DATA devInfoData;
		while (EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), index, devInfoData))
		{
			DWORD requiredSize = 0;
			{
				ExpectedBufferLengthHandler bufferLengthHandler;
				qor::win::api::SetupApi::SetupDiGetDeviceInstanceIdW(
					static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData, nullptr, 0, &requiredSize);
			}
			if (requiredSize == 0)
			{
				++index;
				continue;
			}
			std::vector<wchar_t> buffer(requiredSize + 1, L'\0');
			if (qor::win::api::SetupApi::SetupDiGetDeviceInstanceIdW(
				static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData,
				buffer.data(), requiredSize + 1, &requiredSize))
			{
				if (instanceId == buffer.data())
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

	//File-local bridge (design section 7.3): the portable duplicate-detection comparison std::function is bridged
	//to PSP_DETSIG_CMPPROC; the thunk pins it for the call's duration through the callback's Context parameter.
	struct RegisterCompareContext
	{
		const std::function<bool(const DeviceInfo&, const DeviceInfo&)>* compare;
		DeviceInfoList* list;
	};

	//Resolves a native element to its list index by enumerating and matching DevInst + ClassGuid - the same
	//match CreateDevice/OpenDevice/GetSelectedDevice use; the SDK does not return the index.
	static bool DeviceIndexIn(const DeviceInfoList* list, const ::SP_DEVINFO_DATA& devInfoData, size_t& index)
	{
		size_t candidate = 0;
		::SP_DEVINFO_DATA enumData;
		while (EnumDeviceInfoAt(static_cast<HDEVINFO>(list->ptr()), candidate, enumData))
		{
			if (enumData.DevInst == devInfoData.DevInst &&
				enumData.ClassGuid.Data1 == devInfoData.ClassGuid.Data1 &&
				enumData.ClassGuid.Data2 == devInfoData.ClassGuid.Data2 &&
				enumData.ClassGuid.Data3 == devInfoData.ClassGuid.Data3 &&
				std::memcmp(enumData.ClassGuid.Data4, devInfoData.ClassGuid.Data4, 8) == 0)
			{
				index = candidate;
				return true;
			}
			++candidate;
		}
		return false;
	}

	//Each native element is resolved to a descriptor by enumeration; the bool folds to ERROR_DUPLICATE_FOUND/NO_ERROR
	//per the SDK contract. A null context folds to NO_ERROR (never wired with a null comparison).
	static DWORD CALLBACK RegisterCompareThunk(::HDEVINFO, ::PSP_DEVINFO_DATA NewDeviceData, ::PSP_DEVINFO_DATA ExistingDeviceData, ::PVOID CompareContext)
	{
		const auto* context = static_cast<const RegisterCompareContext*>(CompareContext);
		if (context == nullptr || context->compare == nullptr)
		{
			return NO_ERROR;
		}
		DeviceInfo newDevice;
		DeviceInfo existingDevice;
		size_t newIndex = 0;
		size_t existingIndex = 0;
		if (DeviceIndexIn(context->list, *NewDeviceData, newIndex))
		{
			newDevice = DeviceInfo(*context->list, newIndex);
		}
		if (DeviceIndexIn(context->list, *ExistingDeviceData, existingIndex))
		{
			existingDevice = DeviceInfo(*context->list, existingIndex);
		}
		return (*context->compare)(newDevice, existingDevice) ? ERROR_DUPLICATE_FOUND : NO_ERROR;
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

	//The callback is bridged through RegisterCompareThunk; the SDK requires the FindDups flag whenever a callback is
	//supplied, so flags pass through as given. An empty comparison delegates to the plain registration.
	bool DeviceInfoList::RegisterDevice(DeviceInfo& device, qor::platform::win::DeviceRegisterFlags flags, const std::function<bool(const DeviceInfo&, const DeviceInfo&)>& compare)
	{
		if (device.IsNull())
		{
			return false;
		}
		if (!compare)
		{
			return RegisterDevice(device, flags);
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), device.Index(), devInfoData))
		{
			return false;
		}
		RegisterCompareContext context{ &compare, this };
		return qor::win::api::SetupApi::SetupDiRegisterDeviceInfo(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData,
			static_cast<DWORD>(flags), RegisterCompareThunk,
			const_cast<::PVOID>(static_cast<const void*>(&context)), nullptr) != FALSE;
	}

	bool DeviceInfoList::CancelDriverInfoSearch()
	{
		return qor::win::api::SetupApi::SetupDiCancelDriverInfoSearch(
			static_cast<HDEVINFO>(m_handle.ptr())) != FALSE;
	}


	bool DeviceInfoList::BuildDriverInfoList(DeviceInfo& device, qor::platform::win::DriverType type)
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
		return qor::win::api::SetupApi::SetupDiBuildDriverInfoList(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData, static_cast<DWORD>(type)) != FALSE;
	}

	bool DeviceInfoList::DestroyDriverInfoList(DeviceInfo& device, qor::platform::win::DriverType type)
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
		return qor::win::api::SetupApi::SetupDiDestroyDriverInfoList(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData, static_cast<DWORD>(type)) != FALSE;
	}

	DriverInfo DeviceInfoList::EnumDriverInfo(const DeviceInfo& device, qor::platform::win::DriverType type, size_t index)
	{
		if (device.IsNull())
		{
			return DriverInfo();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return DriverInfo();
		}
		::SP_DRVINFO_DATA_V2_W driverInfoData{};
		InitCbSize(driverInfoData);
		if (qor::win::api::SetupApi::SetupDiEnumDriverInfoW(
			deviceInfoSet, &devInfoData, static_cast<DWORD>(type), static_cast<DWORD>(index), &driverInfoData))
		{
			return DriverInfo(*this, device.Index(), index);
		}
		return DriverInfo();
	}

	qor::platform::win::DriverInfoDetail DeviceInfoList::GetDriverInfoDetail(const DeviceInfo& device, const DriverInfo& driver)
	{
		qor::platform::win::DriverInfoDetail detail{};
		if (device.IsNull() || driver.IsNull())
		{
			detail.cbSize = sizeof(detail);
			return detail;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			detail.cbSize = sizeof(detail);
			return detail;
		}
		::SP_DRVINFO_DATA_V2_W driverInfoData{};
		InitCbSize(driverInfoData);
		if (!qor::win::api::SetupApi::SetupDiEnumDriverInfoW(
			deviceInfoSet, &devInfoData, static_cast<DWORD>(qor::platform::win::NoDriver), static_cast<DWORD>(driver.DriverIndex()), &driverInfoData))
		{
			detail.cbSize = sizeof(detail);
			return detail;
		}
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDriverInfoDetailW(deviceInfoSet, &devInfoData, &driverInfoData, nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			detail.cbSize = sizeof(detail);
			return detail;
		}
		std::vector<uint8_t> buffer(requiredSize, 0);
		auto* detailData = reinterpret_cast<::SP_DRVINFO_DETAIL_DATA_W*>(buffer.data());
		InitCbSize(*detailData);
		if (qor::win::api::SetupApi::SetupDiGetDriverInfoDetailW(
			deviceInfoSet, &devInfoData, &driverInfoData, detailData, requiredSize, &requiredSize))
		{
			detail.cbSize = sizeof(detail);
			detail.InfDate.lowDateTime = detailData->InfDate.dwLowDateTime;
			detail.InfDate.highDateTime = detailData->InfDate.dwHighDateTime;
			detail.CompatIDsOffset = detailData->CompatIDsOffset;
			detail.CompatIDsLength = detailData->CompatIDsLength;
			for (size_t i = 0; i < static_cast<size_t>(qor::platform::win::LineLen); ++i)
			{
				detail.SectionName[i] = detailData->SectionName[i];
			}
			for (size_t i = 0; i < static_cast<size_t>(qor::platform::win::MaxPathName); ++i)
			{
				detail.InfFileName[i] = detailData->InfFileName[i];
			}
			for (size_t i = 0; i < static_cast<size_t>(qor::platform::win::LineLen); ++i)
			{
				detail.DrvDescription[i] = detailData->DrvDescription[i];
			}
			for (size_t i = 0; i < static_cast<size_t>(qor::platform::win::MaxDevicePathLen); ++i)
			{
				detail.HardwareID[i] = detailData->HardwareID[i];
			}
		}
		return detail;
	}

	DriverInfo DeviceInfoList::GetSelectedDriver(const DeviceInfo& device)
	{
		if (device.IsNull())
		{
			return DriverInfo();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return DriverInfo();
		}
		::SP_DRVINFO_DATA_V2_W driverInfoData{};
		InitCbSize(driverInfoData);
		if (qor::win::api::SetupApi::SetupDiGetSelectedDriverW(
			deviceInfoSet, &devInfoData, &driverInfoData))
		{
			return DriverInfo(*this, device.Index(), 0);
		}
		return DriverInfo();
	}

	void DeviceInfoList::SetSelectedDriver(const DeviceInfo& device, const DriverInfo& driver)
	{
		if (device.IsNull() || driver.IsNull())
		{
			return;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return;
		}
		::SP_DRVINFO_DATA_V2_W driverInfoData{};
		InitCbSize(driverInfoData);
		if (qor::win::api::SetupApi::SetupDiEnumDriverInfoW(
			deviceInfoSet, &devInfoData, static_cast<DWORD>(qor::platform::win::NoDriver),
			static_cast<DWORD>(driver.DriverIndex()), &driverInfoData))
		{
			qor::win::api::SetupApi::SetupDiSetSelectedDriverW(
				deviceInfoSet, &devInfoData, &driverInfoData);
		}
	}

	DeviceInfo DeviceInfoList::GetSelectedDevice(const DeviceInfo& device)
	{
		if (device.IsNull())
		{
			return DeviceInfo();
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return DeviceInfo();
		}
		::SP_DEVINFO_DATA selectedData{};
		InitCbSize(selectedData);
		if (qor::win::api::SetupApi::SetupDiGetSelectedDevice(
			deviceInfoSet, &selectedData))
		{
			size_t selectedIndex = 0;
			::SP_DEVINFO_DATA enumData;
			while (EnumDeviceInfoAt(deviceInfoSet, selectedIndex, enumData))
			{
				if (enumData.DevInst == selectedData.DevInst &&
					enumData.ClassGuid.Data1 == selectedData.ClassGuid.Data1 &&
					enumData.ClassGuid.Data2 == selectedData.ClassGuid.Data2 &&
					enumData.ClassGuid.Data3 == selectedData.ClassGuid.Data3 &&
					std::memcmp(enumData.ClassGuid.Data4, selectedData.ClassGuid.Data4, 8) == 0)
				{
					return DeviceInfo(*this, selectedIndex);
				}
				++selectedIndex;
			}
		}
		return DeviceInfo();
	}

	void DeviceInfoList::SetSelectedDevice(const DeviceInfo& device)
	{
		if (device.IsNull())
		{
			return;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			qor::win::api::SetupApi::SetupDiSetSelectedDevice(
				deviceInfoSet, &devInfoData);
		}
	}


	bool DeviceInfoList::CallClassInstaller(unsigned long installFunction, const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiCallClassInstaller(
			static_cast<::DI_FUNCTION>(installFunction),
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::SelectDevice(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiSelectDevice(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::SelectBestCompatDrv(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiSelectBestCompatDrv(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::InstallDevice(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiInstallDevice(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::InstallDriverFiles(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiInstallDriverFiles(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::RegisterCoDeviceInstallers(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiRegisterCoDeviceInstallers(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::RemoveDevice(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiRemoveDevice(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::UnremoveDevice(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiUnremoveDevice(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::RestartDevices(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiRestartDevices(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::ChangeState(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiChangeState(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::AskForOEMDisk(const DeviceInfo& device)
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
		return qor::win::api::SetupApi::SetupDiAskForOEMDisk(
			static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	bool DeviceInfoList::SelectOEMDrv(qor::ref_of<qor::platform::win::Window>::type owner, const DeviceInfo& device)
	{
		if (device.IsNull())
		{
			return false;
		}
		::HWND hwndParent = nullptr;
		if (owner.IsNotNull())
		{
			hwndParent = static_cast<::HWND>(owner->GetHandle().ptr());
		}
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(static_cast<HDEVINFO>(m_handle.ptr()), device.Index(), devInfoData))
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupDiSelectOEMDrv(
			hwndParent, static_cast<HDEVINFO>(m_handle.ptr()), &devInfoData) != FALSE;
	}

	std::vector<unsigned char> DeviceInfoList::GetClassInstallParams(const DeviceInfo& device, unsigned long installFunction)
	{
		std::vector<unsigned char> result;
		if (device.IsNull())
		{
			return result;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return result;
		}
		qor::platform::win::ClassInstallParams header{};
		header.cbSize = sizeof(header);
		header.InstallFunction = installFunction;
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetClassInstallParamsW(
				deviceInfoSet, &devInfoData, reinterpret_cast<::PSP_CLASSINSTALL_HEADER>(&header),
				static_cast<DWORD>(sizeof(header)), &requiredSize);
		}
		if (requiredSize == 0)
		{
			return result;
		}
		std::vector<unsigned char> buffer(requiredSize, 0);
		auto* nativeHeader = reinterpret_cast<::PSP_CLASSINSTALL_HEADER>(buffer.data());
		nativeHeader->cbSize = sizeof(header);
		nativeHeader->InstallFunction = installFunction;
		if (qor::win::api::SetupApi::SetupDiGetClassInstallParamsW(
			deviceInfoSet, &devInfoData, nativeHeader, requiredSize, &requiredSize))
		{
			result.assign(buffer.begin(), buffer.begin() + requiredSize);
		}
		return result;
	}

	void DeviceInfoList::SetClassInstallParams(const DeviceInfo& device, const std::vector<unsigned char>& classInstallParams)
	{
		if (device.IsNull() || classInstallParams.empty())
		{
			return;
		}
		HDEVINFO deviceInfoSet = static_cast<HDEVINFO>(m_handle.ptr());
		::SP_DEVINFO_DATA devInfoData;
		if (!EnumDeviceInfoAt(deviceInfoSet, device.Index(), devInfoData))
		{
			return;
		}
		auto* nativeHeader = reinterpret_cast<::PSP_CLASSINSTALL_HEADER>(const_cast<unsigned char*>(classInstallParams.data()));
		qor::win::api::SetupApi::SetupDiSetClassInstallParamsW(
			deviceInfoSet, &devInfoData, nativeHeader, static_cast<DWORD>(classInstallParams.size()));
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
