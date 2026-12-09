// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/deviceinfolist.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"

using namespace qor::io::win::devices;

//GUID_DEVCLASS_USB from the Windows SDK um/devguid.h (10.0.26100.0), copied at edit time.
static const qor::GUID UsbClassGuid = { 0x36fc9e60, 0xc465, 0x11cf, { 0x80, 0x56, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

//An absent custom property name - no device exposes this, so the read returns RegNone.
static const wchar_t* AbsentPropertyName = L"__QORTestAbsentCustomProperty__";

qor_pp_test_case(absentCustomPropertyReturnsRegNone)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	if (list.DeviceCount() > 0)
	{
		DeviceInfo info = list.At(0);
		RegProperty property = info.GetCustomProperty(AbsentPropertyName);
		qor_pp_assert_that(property.type == qor::platform::win::RegNone).isTrue();
	}
}

qor_pp_test_case(nullListCustomPropertyReturnsRegNone)
{
	DeviceInfo nullInfo;
	RegProperty property = nullInfo.GetCustomProperty(AbsentPropertyName);
	qor_pp_assert_that(property.type == qor::platform::win::RegNone).isTrue();
}

qor_pp_test_case(elementManagementMembersCompileVerification)
{
	//Compile-only references to the mutating members per D151 - the addresses are taken
	//so the compiler verifies the signatures, but none are called.
	DeviceInfoList list;
	auto createDevicePtr = &DeviceInfoList::CreateDevice;
	auto openDevicePtr = &DeviceInfoList::OpenDevice;
	auto deleteDevicePtr = &DeviceInfoList::DeleteDevice;
	//RegisterDevice is overloaded (the comparison-callback overload, design section 7.3); each signature is
	//address-taken explicitly so the compiler verifies both without calling either.
	auto registerDevicePtr = static_cast<bool (DeviceInfoList::*)(DeviceInfo&, qor::platform::win::DeviceRegisterFlags)>(&DeviceInfoList::RegisterDevice);
	auto registerDeviceComparePtr = static_cast<bool (DeviceInfoList::*)(DeviceInfo&, qor::platform::win::DeviceRegisterFlags, const std::function<bool(const DeviceInfo&, const DeviceInfo&)>&)>(&DeviceInfoList::RegisterDevice);
	auto cancelDriverInfoSearchPtr = &DeviceInfoList::CancelDriverInfoSearch;
	(void)createDevicePtr;
	(void)openDevicePtr;
	(void)deleteDevicePtr;
	(void)registerDevicePtr;
	(void)registerDeviceComparePtr;
	(void)cancelDriverInfoSearchPtr;
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
}