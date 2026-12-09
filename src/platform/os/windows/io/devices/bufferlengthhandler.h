// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/bufferlengthhandler.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_BUFFERLENGTHHANDLER
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_BUFFERLENGTHHANDLER

#include "src/configuration/configuration.h"
#include "src/qor/flyers/error/defaulterrorhandler.h"

namespace qor { namespace io { namespace win { namespace devices {

	class ExpectedBufferLengthHandler : public qor::IssueHandler<qor::ErrorBase>
	{
	public:

		virtual bool Handle(const qor::ErrorBase& error);

	};

}}}}//qor::io::win::devices

#endif //QOR_PP_H_OS_WINDOWS_IO_DEVICES_BUFFERLENGTHHANDLER