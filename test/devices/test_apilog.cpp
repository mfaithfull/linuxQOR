// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/apilog.h"

using namespace qor::io::win::devices;

//D161 section 6 live case: ApiLog::ThreadLogToken() returns without error on any host - the raw
//SetupGetThreadLogToken pass-through raises no issue; two consecutive reads report the same token,
//stable on a quiescent host. OpenLog/CloseLog/LogError and the text-log members mutate process-global
//state or write the log - compile-verified only (D151).

qor_pp_test_case(apiLogThreadLogTokenSucceeds)
{
	std::uint32_t first = ApiLog::ThreadLogToken();
	std::uint32_t second = ApiLog::ThreadLogToken();
	qor_pp_assert_that(first == second).isTrue();
}