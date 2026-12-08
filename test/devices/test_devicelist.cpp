// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/deviceinfolist.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"
#include "src/platform/os/windows/io/devices/deviceinterface.h"

using namespace qor::io::win::devices;

//GUID_DEVCLASS_USB from the Windows SDK um/devguid.h (10.0.26100.0), copied at edit time.
static const qor::GUID UsbClassGuid = { 0x36fc9e60, 0xc465, 0x11cf, { 0x80, 0x56, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

//An interface class guid no installed device exposes, so enumeration stops at index 0.
static const qor::GUID UnusedInterfaceClassGuid = { 0x00000001, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } };

qor_pp_test_case(presentAllClassesListIsUsable)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	qor::platform::win::DeviceInfoListDetail detail = list.Detail();
	qor_pp_assert_that(detail.cbSize != 0).isTrue();
}

qor_pp_test_case(deviceCountMatchesEnumeration)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	size_t count = list.DeviceCount();
	size_t enumerated = 0;
	for (size_t i = 0; i < count; ++i)
	{
		DeviceInfo info = list.At(i);
		qor_pp_assert_that(!info.IsNull()).isTrue();
		++enumerated;
	}
	qor_pp_assert_that(enumerated == count).isTrue();
}

qor_pp_test_case(usbListClassMatchesDevices)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(&UsbClassGuid, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	qor_pp_assert_that(list.ListClass() == UsbClassGuid).isTrue();
	size_t count = list.DeviceCount();
	for (size_t i = 0; i < count; ++i)
	{
		DeviceInfo info = list.At(i);
		qor_pp_assert_that(info.ClassGuid() == list.ListClass()).isTrue();
	}
}

qor_pp_test_case(unusedInterfaceClassStopsCleanly)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	if (list.DeviceCount() > 0)
	{
		DeviceInfo info = list.At(0);
		DeviceInterface iface = list.EnumInterface(info, UnusedInterfaceClassGuid, 0);
		qor_pp_assert_that(iface.IsNull()).isTrue();
	}
}