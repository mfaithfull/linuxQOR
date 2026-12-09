// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/infline.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_INFLINE
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_INFLINE

#include "src/platform/os/windows/common/structures.h"

namespace qor { namespace io { namespace win { namespace devices {

	//InfLine: value type holding an InfContext by value. The SDK mutates contexts in place and three
	//consumers pass the context by pointer (GetActualModelsSection, SetupInstallFile, phase 6's
	//WriteTextLogInfLine); the field-for-field copy from the SDK INFCONTEXT retains its Inf/CurrentInf
	//pointers, so &context() is a valid native context for the call that produced the line.
	//
	//Design Â§4.4 use restriction: a line may not outlive the call that produced it in a way the SDK does
	//not already allow. No handle; copyable; default-constructs zeroed.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) InfLine
	{
	public:

		InfLine() : m_context{ nullptr, nullptr, 0, 0 }
		{
		}

		bool IsNull() const
		{
			return m_context.Inf == nullptr;
		}

		unsigned long Section() const
		{
			return m_context.Section;
		}

		unsigned long Line() const
		{
			return m_context.Line;
		}

		qor::platform::win::InfContext& context()
		{
			return m_context;
		}

		const qor::platform::win::InfContext& context() const
		{
			return m_context;
		}

	private:

		qor::platform::win::InfContext m_context;
	};

}}}} //qor::io::win::devices

#endif //QOR_PP_H_OS_WINDOWS_IO_DEVICES_INFLINE
