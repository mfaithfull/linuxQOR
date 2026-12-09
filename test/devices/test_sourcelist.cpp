// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/sourcelist.h"

using namespace qor::io::win::devices;

//D161 section 6 live case: SourceList::Query succeeds on any host - shape asserted, the vector may be
//empty. Query folds SetupQuerySourceListW + SetupFreeSourceListW into one RAII-in-cpp call (D161 section
//3); the free runs on every exit path. Set/Add/Remove/CancelTemporary mutate the process-global source
//list - compile-verified only (D151). Two consecutive queries report the same count: the temporary
//source list is stable on a quiescent host.

qor_pp_test_case(sourceListQuerySucceeds)
{
	std::vector<std::wstring> first = SourceList::Query(0);
	std::vector<std::wstring> second = SourceList::Query(0);
	qor_pp_assert_that(first.size() == second.size()).isTrue();
}