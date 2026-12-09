// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/classimagelist.h"

using namespace qor::io::win::devices;

//D160 section 5 live case: TheClassImageList() lazily initializes over SetupDiGetClassImageList without
//error on any host. Shape assertion only - the instance exists; never the presence of specific classes.
//IndexOf and BitmapIndex are compile-verified only (their results depend on the OS image-list content).

qor_pp_test_case(classImageListInitializesWithoutError)
{
	auto classImageList = qor::TheClassImageList();
	qor_pp_assert_that(classImageList.IsNotNull()).isTrue();
}