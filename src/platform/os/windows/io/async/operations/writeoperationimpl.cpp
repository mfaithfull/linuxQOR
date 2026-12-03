// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/async/operations/writeoperationimpl.md

#include "src/configuration/configuration.h"
#include "writeop.h"

#include "src/platform/os/windows/api_layer/kernel/kernel32.h"
#include <system_error>

namespace qor { namespace io { namespace async { namespace win {

	bool WriteOperationImpl::try_start(win32_overlapped_operation_base& operation) noexcept
	{
        const DWORD numberOfBytesToWrite = m_buffer.len <= 0xFFFFFFFF ? static_cast<DWORD>(m_buffer.len) : DWORD(0xFFFFFFFF);

		DWORD numberOfBytesWritten = 0;
        BOOL ok = qor::win::api::Kernel32::WriteFile(
            m_file->m_handle,
            m_buffer.buf,
            numberOfBytesToWrite,
            &numberOfBytesWritten,
            operation.get_overlapped());
        const DWORD lastError = qor::win::api::Kernel32::GetLastError();
		if (!ok && lastError != ERROR_IO_PENDING)
		{
            // Failed synchronously, so no completion packet is posted and
            // the awaiting coroutine can be resumed without suspending.

            operation.m_errorCode = lastError;
            operation.m_numberOfBytesTransferred = 0;

            return false;
		}

		// A handle associated with an I/O completion port posts a completion
		// packet even when WriteFile returns TRUE, so always wait for the
		// packet rather than resuming here.
		return true;
	}

	void WriteOperationImpl::cancel(win32_overlapped_operation_base& operation) noexcept
	{
        qor::win::api::Kernel32::CancelIoEx(reinterpret_cast<HANDLE>(m_file->m_handle), operation.get_overlapped());
	}

}}}}//qor::io::async::win
