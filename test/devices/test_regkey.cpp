// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/regkey.h"
#include "src/platform/os/windows/api_layer/setup/setup.h"

using namespace qor::io::win::devices;
using namespace qor::win::api;

// Define GUID_DEVCLASS_USB and KEY_READ locally to minimize system header exposure
// GUID_DEVCLASS_USB: {a5dcbf10-6530-11d2-901f-00c04fb951ed}
static const GUID GUID_DEVCLASS_USB_LOCAL = {0xa5dcbf10, 0x6530, 0x11d2, {0x90, 0x1f, 0x00, 0xc0, 0x4f, 0xb9, 0x51, 0xed}};
// KEY_READ: 0x20019 (from winreg.h)
static const unsigned long KEY_READ_LOCAL = 0x20019;

qor_pp_test_case(defaultConstructedRegKeyIsNull)
{
    RegKey key;
    qor_pp_assert_that(key.IsNull()).isTrue();
    qor_pp_assert_that(static_cast<bool>(key)).isFalse();
}

qor_pp_test_case(detachOnNullIsSafe)
{
    RegKey key;
    void* h = key.Detach();
    bool isNull = (h == nullptr);
    qor_pp_assert_that(isNull).isTrue();
    qor_pp_assert_that(key.IsNull()).isTrue();
}

qor_pp_test_case(moveConstructorNullsSource)
{
    RegKey original(reinterpret_cast<void*>(0x1234));
    RegKey moved(std::move(original));
    void* movedPtr = moved.ptr();
    qor_pp_assert_that(movedPtr != nullptr).isTrue();
    qor_pp_assert_that(original.IsNull()).isTrue();
}

qor_pp_test_case(liveReadOnlyOpenOfClassRegKey)
{
    HKEY hKey = SetupApi::SetupDiOpenClassRegKey(&GUID_DEVCLASS_USB_LOCAL, KEY_READ_LOCAL);
    bool notNull = (hKey != nullptr);
    qor_pp_assert_that(notNull).isTrue();
    RegKey key(hKey);
    qor_pp_assert_that(key.IsNull()).isFalse();
    qor_pp_assert_that(static_cast<bool>(key)).isTrue();
}