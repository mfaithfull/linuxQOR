// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/datastructures/guid.h"
#include "src/platform/os/windows/io/devices/classinfo.h"

using namespace qor::io::win::devices;

//D161 section 6 live case: BuildClassInfoList succeeds on the local machine - shape asserted, emptiness
//tolerated. The call returns a GUID vector without raising on any host; a minimal host need not carry any
//setup classes, so the vector may be empty. Two consecutive calls report the same count: the installed-
//class list is stable on a quiescent host. GetINFClass is INF-file dependent and the remaining ClassInfo
//members are host-dependent or mutating - compile-verified only (D151). The machine-qualified Ex fold
//compiles (exercised by the winqor_devices build), not run here.

qor_pp_test_case(classInfoBuildsClassInfoList)
{
	std::vector<qor::GUID> first = ClassInfo::BuildClassInfoList(0);
	std::vector<qor::GUID> second = ClassInfo::BuildClassInfoList(0);
	qor_pp_assert_that(first.size() == second.size()).isTrue();
}