// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/error/handler.h"
#include "src/platform/os/windows/io/devices/deviceinfolist.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"
#include "src/platform/os/windows/api_layer/setup/setup.h"

using namespace qor::io::win::devices;

//A registry property code outside the SPDRP range, so the read is known-absent on any device.
static const unsigned long AbsentRegistryProperty = 0x80000000;

//DEVPKEY_Device_InstanceId's fmtid (common/constants.h) with a pid no device carries.
static const qor::platform::win::DevPropKey AbsentDevicePropKey = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 0xFFFF };

//A test-local handler that swallows ERROR_INSUFFICIENT_BUFFER so the two-pass count probe can run
//without the issue escalating; mirrors ExpectedBufferLengthHandler's 122 branch (the module's handler
//is not exported, so the test carries its own rather than widening the DLL's export surface).
class InsufficientBufferSwallower : public qor::IssueHandler<qor::ErrorBase>
{
public:

	virtual bool Handle(const qor::ErrorBase&) override
	{
		return ::GetLastError() == ERROR_INSUFFICIENT_BUFFER;
	}
};



qor_pp_test_case(instanceIdIsNonEmptyWithoutEmbeddedNuls)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	if (list.DeviceCount() > 0)
	{
		DeviceInfo info = list.At(0);
		std::wstring instanceId = info.InstanceId();
		qor_pp_assert_that(!instanceId.empty()).isTrue();
		qor_pp_assert_that(instanceId.find(L'\0') == std::wstring::npos).isTrue();
	}
}

qor_pp_test_case(propertyKeysMatchTwoPassCount)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	if (list.DeviceCount() > 0)
	{
		DeviceInfo info = list.At(0);
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		qor::win::api::SetupApi::SetupDiEnumDeviceInfo(static_cast<HDEVINFO>(list.ptr()), 0, &devInfoData);
		DWORD requiredCount = 0;
		{
			InsufficientBufferSwallower bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetDevicePropertyKeys(
				static_cast<HDEVINFO>(list.ptr()), &devInfoData, nullptr, 0, &requiredCount, 0);
		}
		std::vector<qor::platform::win::DevPropKey> keys = info.GetPropertyKeys();
		qor_pp_assert_that(keys.size() == requiredCount).isTrue();
	}
}

qor_pp_test_case(absentPropertyReadsReturnRegNone)
{
	DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
		static_cast<qor::platform::win::DeviceScanFlags>(qor::platform::win::Present | qor::platform::win::AllClasses), nullptr);
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	if (list.DeviceCount() > 0)
	{
		DeviceInfo info = list.At(0);
		RegProperty deviceProperty = info.GetProperty(AbsentDevicePropKey);
		qor_pp_assert_that(deviceProperty.type == qor::platform::win::RegNone).isTrue();
		RegProperty registryProperty = info.GetRegistryProperty(AbsentRegistryProperty);
		qor_pp_assert_that(registryProperty.type == qor::platform::win::RegNone).isTrue();
	}
	DeviceInfo nullInfo;
	RegProperty nullDeviceProperty = nullInfo.GetProperty(AbsentDevicePropKey);
	qor_pp_assert_that(nullDeviceProperty.type == qor::platform::win::RegNone).isTrue();
	RegProperty nullRegistryProperty = nullInfo.GetRegistryProperty(AbsentRegistryProperty);
	qor_pp_assert_that(nullRegistryProperty.type == qor::platform::win::RegNone).isTrue();
}

qor_pp_test_case(propertySettersCompileVerification)
{
	//Compile-only references to the mutating members per D151 - the addresses are taken
	//so the compiler verifies the signatures, but none are called.
	DeviceInfo info;
	auto setRegistryPropertyPtr = &DeviceInfo::SetRegistryProperty;
	auto setPropertyPtr = &DeviceInfo::SetProperty;
	(void)setRegistryPropertyPtr;
	(void)setPropertyPtr;
	qor_pp_assert_that(info.IsNull()).isTrue();
}