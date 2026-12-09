// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/deviceinfolist.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"
#include "src/platform/os/windows/io/devices/deviceinterface.h"

#include <string>

using namespace qor::io::win::devices;

//GUID_DEVINTERFACE_USB_DEVICE from the Windows SDK shared/usbiodef.h (10.0.26100.0).
static const qor::GUID UsbInterfaceClassGuid = { 0xa5dcbf10, 0x6530, 0x11d2, { 0x90, 0x1f, 0x00, 0xc0, 0x4f, 0xb9, 0x51, 0xed } };

//An interface class guid no installed device exposes, so enumeration stops at index 0.
static const qor::GUID UnusedInterfaceClassGuid = { 0x00000001, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } };

//A device path string no installed device carries.
static const wchar_t* AbsentDevicePath = L"\\\\?\\usb#vid_dead&pid_beef#0&1#{a5dcbf10-6530-11d2-901f-00c04fb951ed}";

//A property key no device exposes, so the read yields RegNone.
static const qor::platform::win::DevPropKey AbsentPropertyKey = { { 0x00000001, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, 1 };

//Returns the device path of the first present device that exposes a USB interface, or an
//empty string when no installed device does. The hardware-dependent read tests guard on it
//so the pass stays green on a machine with no USB interface exposed.
static std::wstring FirstUsbInterfacePath()
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	if (!static_cast<bool>(list))
	{
		return std::wstring();
	}
	size_t count = list.DeviceCount();
	for (size_t i = 0; i < count; ++i)
	{
		DeviceInfo info = list.At(i);
		DeviceInterface iface = list.EnumInterface(info, UsbInterfaceClassGuid, 0);
		if (!iface.IsNull())
		{
			qor::platform::win::DeviceInterfaceDetail detail = iface.GetDetail();
			if (detail.cbSize != 0 && detail.DevicePath[0] != 0)
			{
				return std::wstring(detail.DevicePath);
			}
		}
	}
	return std::wstring();
}

qor_pp_test_case(openInterfaceRoundTripsTheDetailPath)
{
	std::wstring path = FirstUsbInterfacePath();
	if (path.empty())
	{
		return;
	}
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	DeviceInterface iface = list.OpenInterface(path, qor::platform::win::NoAdd);
	qor_pp_assert_that(!iface.IsNull()).isTrue();
	qor::platform::win::DeviceInterfaceDetail detail = iface.GetDetail();
	qor_pp_assert_that(detail.cbSize != 0).isTrue();
	qor_pp_assert_that(std::wstring(detail.DevicePath) == path).isTrue();
}

qor_pp_test_case(openInterfaceAbsentPathIsNull)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	DeviceInterface iface = list.OpenInterface(AbsentDevicePath, qor::platform::win::NoAdd);
	qor_pp_assert_that(iface.IsNull()).isTrue();
}

qor_pp_test_case(interfaceClassReportsTheEnumeratedGuid)
{
	std::wstring path = FirstUsbInterfacePath();
	if (path.empty())
	{
		return;
	}
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	DeviceInterface iface = list.OpenInterface(path, qor::platform::win::NoAdd);
	qor_pp_assert_that(!iface.IsNull()).isTrue();
	qor_pp_assert_that(iface.InterfaceClass() == UsbInterfaceClassGuid).isTrue();
}

qor_pp_test_case(aliasWithAnUnusedClassIsNull)
{
	std::wstring path = FirstUsbInterfacePath();
	if (path.empty())
	{
		return;
	}
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	DeviceInterface iface = list.OpenInterface(path, qor::platform::win::NoAdd);
	qor_pp_assert_that(!iface.IsNull()).isTrue();
	qor_pp_assert_that(iface.Alias(UnusedInterfaceClassGuid).IsNull()).isTrue();
}

qor_pp_test_case(absentInterfacePropertyReturnsRegNone)
{
	std::wstring path = FirstUsbInterfacePath();
	if (path.empty())
	{
		return;
	}
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	DeviceInterface iface = list.OpenInterface(path, qor::platform::win::NoAdd);
	qor_pp_assert_that(!iface.IsNull()).isTrue();
	RegProperty property = iface.GetProperty(AbsentPropertyKey);
	qor_pp_assert_that(property.type == qor::platform::win::RegNone).isTrue();
}

qor_pp_test_case(nullInterfaceReadsAreSafe)
{
	DeviceInterface iface;
	qor_pp_assert_that(iface.IsNull()).isTrue();
	qor::platform::win::DeviceInterfaceDetail detail = iface.GetDetail();
	qor_pp_assert_that(detail.cbSize == 0).isTrue();
	qor_pp_assert_that(iface.InterfaceClass() == qor::null_guid).isTrue();
	qor_pp_assert_that(iface.Alias(UsbInterfaceClassGuid).IsNull()).isTrue();
	RegProperty property = iface.GetProperty(AbsentPropertyKey);
	qor_pp_assert_that(property.type == qor::platform::win::RegNone).isTrue();
	std::vector<qor::platform::win::DevPropKey> keys = iface.GetPropertyKeys();
	qor_pp_assert_that(keys.empty()).isTrue();
}

qor_pp_test_case(interfaceManagementMutatingMembersCompileVerification)
{
	//Compile-only references to the mutating members per D151 - the addresses are taken
	//so the compiler verifies the signatures, but none are called.
	DeviceInfoList list;
	auto setDefaultPtr = &DeviceInterface::SetDefault;
	auto removePtr = &DeviceInterface::Remove;
	auto createRegKeyPtr = static_cast<RegKey (DeviceInterface::*)(unsigned long)>(&DeviceInterface::CreateRegKey);
	auto openRegKeyPtr = &DeviceInterface::OpenRegKey;
	auto deleteRegKeyPtr = &DeviceInterface::DeleteRegKey;
	auto setPropertyPtr = &DeviceInterface::SetProperty;
	(void)setDefaultPtr;
	(void)removePtr;
	(void)createRegKeyPtr;
	(void)openRegKeyPtr;
	(void)deleteRegKeyPtr;
	(void)setPropertyPtr;
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
}