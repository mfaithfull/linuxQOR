// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/error/handler.h"
#include "src/platform/os/windows/io/devices/deviceinfolist.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"
#include "src/platform/os/windows/io/devices/deviceinterface.h"
#include "src/platform/os/windows/io/devices/inffile.h"
#include "src/platform/os/windows/io/devices/regkey.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

using namespace qor::io::win::devices;

//GUID_DEVINTERFACE_USB_DEVICE from the Windows SDK shared/usbiodef.h (10.0.26100.0).
static const qor::GUID UsbInterfaceClassGuid = { 0xa5dcbf10, 0x6530, 0x11d2, { 0x90, 0x1f, 0x00, 0xc0, 0x4f, 0xb9, 0x51, 0xed } };

//GUID_DEVCLASS_USB from the Windows SDK shared/devguid.h (10.0.26100.0), copied at edit time.
static const qor::GUID UsbClassGuid = { 0x36fc9e60, 0xc465, 0x11cf, { 0x80, 0x56, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

//KEY_READ: 0x20019 (from winreg.h). The SDK macro is not used so the access value stays a plain
//unsigned long, mirroring test_regkey.cpp.
static const unsigned long KeyReadAccess = 0x20019;

//DICS_FLAG_GLOBAL: 0x00000001 (from SetupAPI.h), the scope of a device reg key read across all
//hardware profiles.
static const unsigned long DicsFlagGlobal = 0x00000001;

//DIREG_DEV: 0x00000001 (from SetupAPI.h), the device key type.
static const unsigned long DiregDev = 0x00000001;

//A property key no interface exposes, so the read yields RegNone.
static const qor::platform::win::DevPropKey AbsentPropertyKey = { { 0x00000001, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, 1 };

//A test-local handler that swallows ERROR_INSUFFICIENT_BUFFER so the two-pass count probe can run
//without the issue escalating; mirrors test_deviceprops.cpp's handler (the module's handler is not
//exported, so the test carries its own rather than widening the DLL's export surface).
class InsufficientBufferSwallower : public qor::IssueHandler<qor::ErrorBase>
{
public:

	virtual bool Handle(const qor::ErrorBase&) override
	{
		return ::GetLastError() == ERROR_INSUFFICIENT_BUFFER;
	}
};

//The device index of the first present device that exposes a USB interface, or found = false when
//no installed device does. The descriptor itself cannot cross the helper's list scope (it holds a
//back-reference to the owning list), so each case rebuilds its own descriptor from the index.
struct UsbInterfaceLocation
{
	bool found;
	size_t deviceIndex;
};

static UsbInterfaceLocation FirstUsbInterface()
{
	UsbInterfaceLocation location;
	location.found = false;
	location.deviceIndex = 0;
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	if (!static_cast<bool>(list))
	{
		return location;
	}
	size_t count = list.DeviceCount();
	for (size_t i = 0; i < count; ++i)
	{
		DeviceInfo info = list.At(i);
		DeviceInterface descriptor = list.EnumInterface(info, UsbInterfaceClassGuid, 0);
		if (!descriptor.IsNull())
		{
			location.found = true;
			location.deviceIndex = i;
			return location;
		}
	}
	return location;
}

qor_pp_test_case(openInterfaceRegKeyReadShape)
{
	UsbInterfaceLocation location = FirstUsbInterface();
	if (!location.found)
	{
		return;
	}
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	DeviceInfo info = list.At(location.deviceIndex);
	DeviceInterface descriptor = list.EnumInterface(info, UsbInterfaceClassGuid, 0);
	if (descriptor.IsNull())
	{
		return;
	}
	//D151 shape only: the read either yields a key or a null, and neither is an error. A non-null
	//key closes through the RegKey destructor when it leaves scope here.
	RegKey key = descriptor.OpenRegKey(KeyReadAccess);
	qor_pp_assert_that(key.IsNull() || key.ptr() != nullptr).isTrue();
}

qor_pp_test_case(interfacePropertyKeysMatchTwoPassCount)
{
	UsbInterfaceLocation location = FirstUsbInterface();
	if (!location.found)
	{
		return;
	}
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	DeviceInfo info = list.At(location.deviceIndex);
	DeviceInterface descriptor = list.EnumInterface(info, UsbInterfaceClassGuid, 0);
	if (descriptor.IsNull())
	{
		return;
	}
	//Rebuild the interface's native struct over the list's own handle for the independent count probe.
	::SP_DEVINFO_DATA devInfoData;
	devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
	qor::win::api::SetupApi::SetupDiEnumDeviceInfo(static_cast<HDEVINFO>(list.ptr()), static_cast<DWORD>(location.deviceIndex), &devInfoData);
	::SP_DEVICE_INTERFACE_DATA interfaceData;
	interfaceData.cbSize = sizeof(::SP_DEVICE_INTERFACE_DATA);
	//::GUID and qor::GUID are field-for-field identical layout.
	::GUID nativeInterfaceClassGuid = *reinterpret_cast<const ::GUID*>(&UsbInterfaceClassGuid);
	qor::win::api::SetupApi::SetupDiEnumDeviceInterfaces(static_cast<HDEVINFO>(list.ptr()), &devInfoData, &nativeInterfaceClassGuid, 0, &interfaceData);
	DWORD requiredCount = 0;
	{
		InsufficientBufferSwallower bufferLengthHandler;
		qor::win::api::SetupApi::SetupDiGetDeviceInterfacePropertyKeys(
			static_cast<HDEVINFO>(list.ptr()), &interfaceData, nullptr, 0, &requiredCount, 0);
	}
	std::vector<qor::platform::win::DevPropKey> keys = descriptor.GetPropertyKeys();
	qor_pp_assert_that(keys.size() == requiredCount).isTrue();
}

qor_pp_test_case(absentInterfaceRegPropertyReturnsRegNone)
{
	UsbInterfaceLocation location = FirstUsbInterface();
	if (!location.found)
	{
		return;
	}
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	DeviceInfo info = list.At(location.deviceIndex);
	DeviceInterface descriptor = list.EnumInterface(info, UsbInterfaceClassGuid, 0);
	if (descriptor.IsNull())
	{
		return;
	}
	RegProperty property = descriptor.GetProperty(AbsentPropertyKey);
	qor_pp_assert_that(property.type == qor::platform::win::RegNone).isTrue();
}

qor_pp_test_case(interfaceRegKeyMutatingMembersCompileVerification)
{
	//Compile-only references to the mutating members per D151 - the addresses are taken
	//so the compiler verifies the signatures, but none are called.
	DeviceInterface descriptor;
	auto createRegKeyPtr = static_cast<RegKey (DeviceInterface::*)(unsigned long)>(&DeviceInterface::CreateRegKey);
	auto deleteRegKeyPtr = &DeviceInterface::DeleteRegKey;
	auto setPropertyPtr = &DeviceInterface::SetProperty;
	(void)createRegKeyPtr;
	(void)deleteRegKeyPtr;
	(void)setPropertyPtr;
	qor_pp_assert_that(descriptor.IsNull()).isTrue();
}

qor_pp_test_case(openDevRegKeyReadShape)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(&UsbClassGuid, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	if (list.DeviceCount() > 0)
	{
		DeviceInfo info = list.At(0);
		//D151 shape only: the read either yields a key or a null, and neither is an error. A
		//non-null key closes through the RegKey destructor when it leaves scope here.
		RegKey key = list.OpenDevRegKey(info, DicsFlagGlobal, 0, DiregDev, KeyReadAccess);
		qor_pp_assert_that(key.IsNull() || key.ptr() != nullptr).isTrue();
	}
}

qor_pp_test_case(deviceRegKeyMutatingMembersCompileVerification)
{
	//Compile-only references to the mutating members per D151 - the addresses are taken
	//so the compiler verifies the signatures, but none are called.
	DeviceInfoList list;
	auto createDevRegKeyPtr = static_cast<RegKey (DeviceInfoList::*)(const DeviceInfo&, unsigned long, unsigned long, unsigned long)>(&DeviceInfoList::CreateDevRegKey);
	auto deleteDevRegKeyPtr = &DeviceInfoList::DeleteDevRegKey;
	(void)createDevRegKeyPtr;
	(void)deleteDevRegKeyPtr;
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
}

//D158 section 4 closes the D155 section 2 deferral: the InfFile-taking overloads of the two
//create-reg-key wrappers are compile-verified only, never executed (D151). The typed pointers select
//the overload explicitly, since the bare address of an overloaded name is now ambiguous.
qor_pp_test_case(infRegKeyOverloadsCompileVerification)
{
	auto createInterfaceRegKeyWithInf = static_cast<RegKey (DeviceInterface::*)(unsigned long, const InfFile&, const std::wstring&)>(&DeviceInterface::CreateRegKey);
	auto createDevRegKeyWithInf = static_cast<RegKey (DeviceInfoList::*)(const DeviceInfo&, unsigned long, unsigned long, unsigned long, const InfFile&, const std::wstring&)>(&DeviceInfoList::CreateDevRegKey);
	(void)createInterfaceRegKeyWithInf;
	(void)createDevRegKeyWithInf;
	qor_pp_assert_that(static_cast<bool>(DeviceInfoList())).isTrue();
}