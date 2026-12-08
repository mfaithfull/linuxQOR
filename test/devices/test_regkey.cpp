// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/regkey.h"
#include "src/platform/os/windows/api_layer/setup/setup.h"

using namespace qor::io::win::devices;
using namespace qor::win::api;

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
    //0x1234 is a sentinel, not a real key, so it is released here rather than
    //left for the destructor to hand to RegCloseKey.
    moved.Detach();
}

qor_pp_test_case(liveReadOnlyOpenOfClassRegKey)
{
    //NULL opens the machine-wide top-level class key, present on every Windows
    //install. A specific class GUID need not be installed on a given machine, and
    //D151 has tests assert shape, not the presence of specific devices.
    HKEY hKey = SetupApi::SetupDiOpenClassRegKey(nullptr, KEY_READ_LOCAL);
    bool notNull = (hKey != nullptr);
    qor_pp_assert_that(notNull).isTrue();
    RegKey key(hKey);
    qor_pp_assert_that(key.IsNull()).isFalse();
    qor_pp_assert_that(static_cast<bool>(key)).isTrue();
}