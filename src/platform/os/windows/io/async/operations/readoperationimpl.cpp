// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/async/operations/readoperationimpl.md

#include "src/configuration/configuration.h"
#include "readop.h"

#include "src/platform/os/windows/api_layer/kernel/kernel32.h"
#include <system_error>

namespace qor { namespace io { namespace async { namespace win {

	bool ReadOperationImpl::try_start(win32_overlapped_operation_base& operation) noexcept
	{
        const DWORD numberOfBytesToRead = m_buffer.len <= 0xFFFFFFFF ? static_cast<DWORD>(m_buffer.len) : DWORD(0xFFFFFFFF);

		DWORD numberOfBytesRead = 0;
        BOOL ok = qor::win::api::Kernel32::ReadFile(
            m_file->m_handle,
            const_cast<char*>(m_buffer.buf),
            numberOfBytesToRead,
            &numberOfBytesRead,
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
		// packet even when ReadFile returns TRUE, so always wait for the
		// packet rather than resuming here.
		return true;
	}

	void ReadOperationImpl::cancel(win32_overlapped_operation_base& operation) noexcept
	{
        qor::win::api::Kernel32::CancelIoEx(reinterpret_cast<HANDLE>(m_file->m_handle), operation.get_overlapped());
	}

}}}}//qor::io::async::win
