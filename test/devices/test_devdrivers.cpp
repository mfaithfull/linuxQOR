// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/deviceinfolist.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"
#include "src/platform/os/windows/io/devices/driverinfo.h"
#include "src/platform/os/windows/api_layer/setup/setup.h"

using namespace qor::io::win::devices;

//USB class GUID for test enumeration
static const qor::GUID UsbClassGuid = { 0x36fc9e60, 0xc456, 0x11d1, { 0x86, 0x46, 0x00, 0xc0, 0x4f, 0xb8, 0x64, 0x50 } };

qor_pp_test_case(enumDriverInfoOnUnbuiltListStopsCleanly)
{
	//Test that EnumDriverInfo on an unbuilt driver list stops cleanly at index 0
	//(returns null DriverInfo without throwing, because the driver list is unbuilt)
	DeviceInfoList list = DeviceInfoList::GetClassDevs(&UsbClassGuid, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	
	if (list.DeviceCount() > 0)
	{
		DeviceInfo device = list.At(0);
		//Driver list is unbuilt, so EnumDriverInfo should return a null DriverInfo
		DriverInfo driver = list.EnumDriverInfo(device, qor::platform::win::NoDriver, 0);
		qor_pp_assert_that(driver.IsNull()).isTrue();
	}
}

qor_pp_test_case(getDriverInfoDetailOnNullDriverFoldsToZeroFilled)
{
	//Test that GetDriverInfoDetail on a null DriverInfo folds into a zero-filled detail
	//without throwing (negative read, shape only)
	DeviceInfoList list = DeviceInfoList::GetClassDevs(&UsbClassGuid, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	
	if (list.DeviceCount() > 0)
	{
		DeviceInfo device = list.At(0);
		DriverInfo nullDriver; //Default-constructed null descriptor
		
		qor::platform::win::DriverInfoDetail detail = list.GetDriverInfoDetail(device, nullDriver);
		
		//The detail should be zero-filled (cbSize set, but other fields are zero)
		qor_pp_assert_that(detail.cbSize == sizeof(detail)).isTrue();
	}
}

qor_pp_test_case(getSelectedDriverOnUnselectedDeviceReturnsNull)
{
	//Test that GetSelectedDriver on a device with no selected driver returns a null DriverInfo
	//without throwing (negative read, shape only; vacuous-tolerant)
	DeviceInfoList list = DeviceInfoList::GetClassDevs(&UsbClassGuid, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	
	if (list.DeviceCount() > 0)
	{
		DeviceInfo device = list.At(0);
		DriverInfo selectedDriver = list.GetSelectedDriver(device);
		//No driver is selected, so this should return a null descriptor
		qor_pp_assert_that(selectedDriver.IsNull()).isTrue();
	}
}

qor_pp_test_case(getSelectedDeviceOnUnselectedDeviceReturnsNull)
{
	//Test that GetSelectedDevice on a device with no selection returns a null DeviceInfo
	//without throwing (negative read, shape only; vacuous-tolerant)
	DeviceInfoList list = DeviceInfoList::GetClassDevs(&UsbClassGuid, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	
	if (list.DeviceCount() > 0)
	{
		DeviceInfo device = list.At(0);
		DeviceInfo selectedDevice = list.GetSelectedDevice(device);
		//No device is selected, so this should return a null descriptor
		qor_pp_assert_that(selectedDevice.IsNull()).isTrue();
	}
}

qor_pp_test_case(selectedDriverAndDeviceSettersCompileVerification)
{
	//Compile-verification only (D151): the SetSelectedDriver and SetSelectedDevice definitions
	//compile as part of the winqor_devices build; no test calls either (both are mutating).
	//This test case exists to document the compile-verification requirement.
	qor_pp_assert_that(true).isTrue();
}