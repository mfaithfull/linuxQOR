// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/diskspace.h"
#include "src/platform/os/windows/api_layer/setup/setup.h"

#include <vector>

using namespace qor::io::win::devices;

//Slice 1: disk space list lifecycle and queries (D151 allow-list: create/destroy/QueryDrives). The
//constructor creates via SetupCreateDiskSpaceListW and the destructor destroys via
//SetupDestroyDiskSpaceList; a fresh list references no drives.

qor_pp_test_case(diskSpaceListCreatesAndDestroysCleanly)
{
	DiskSpaceList list(qor::platform::win::DiskSpaceListFlags(0));
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	qor_pp_assert_that(list.IsNull()).isFalse();
	//The destructor destroys the list; a create/destroy cycle without error is the assertion.
}

qor_pp_test_case(diskSpaceListFreshQueryDrivesIsEmpty)
{
	DiskSpaceList list(qor::platform::win::DiskSpaceListFlags(0));
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
	std::vector<std::wstring> drives = list.QueryDrives();
	qor_pp_assert_that(drives.empty()).isTrue();
}

//Compile-verification pass (D151 + D159 section 5): Duplicate, QuerySpaceRequired (host-dependent),
//Adjust and the Add/Remove families are referenced from the build and never executed.

qor_pp_test_case(diskSpaceListMutatingMembersCompileVerification)
{
	auto duplicate = &DiskSpaceList::Duplicate;
	auto querySpaceRequired = &DiskSpaceList::QuerySpaceRequired;
	auto adjust = &DiskSpaceList::Adjust;
	auto add = &DiskSpaceList::Add;
	auto addSection = &DiskSpaceList::AddSection;
	auto addInstallSection = &DiskSpaceList::AddInstallSection;
	auto remove = &DiskSpaceList::Remove;
	auto removeSection = &DiskSpaceList::RemoveSection;
	auto removeInstallSection = &DiskSpaceList::RemoveInstallSection;

	(void)duplicate;
	(void)querySpaceRequired;
	(void)adjust;
	(void)add;
	(void)addSection;
	(void)addInstallSection;
	(void)remove;
	(void)removeSection;
	(void)removeInstallSection;

	DiskSpaceList list(qor::platform::win::DiskSpaceListFlags(0));
	qor_pp_assert_that(static_cast<bool>(list)).isTrue();
}