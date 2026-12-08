// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/types.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_TYPES
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_TYPES

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "src/platform/os/windows/common/structures.h"

namespace qor { namespace io { namespace win { namespace devices {

	struct RegProperty
	{
		qor::platform::win::RegPropertyType type{qor::platform::win::RegNone};
		std::wstring text;
		std::vector<uint8_t> binary;
		unsigned long numeric;
	};

	typedef std::function<bool(unsigned, const std::wstring&)> FileQueueProgress;

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_TYPES