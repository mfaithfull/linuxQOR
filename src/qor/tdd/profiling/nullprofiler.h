// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/tdd/profiling/nullprofiler.md

#ifndef QOR_PP_H_NULLPROFILER
#define QOR_PP_H_NULLPROFILER

#include "src/qor/tdd/profiling/iprofilereceiver.h"

namespace qor {

	class NullProfiler final
	{
	public:

		constexpr NullProfiler(IProfileReceiver*, bool) {}
		~NullProfiler() = default;
	};

}//qor

#endif//QOR_PP_H_NULLPROFILER
