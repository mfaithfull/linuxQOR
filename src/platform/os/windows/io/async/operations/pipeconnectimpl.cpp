// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/async/operations/pipeconnectimpl.md

#include "src/configuration/configuration.h"

#include <system_error>
#include "pipeconnectop.h"

#include "src/platform/os/windows/api_layer/winsock2/ws2.h"
#include "src/platform/os/windows/api_layer/kernel/kernel32.h"

using namespace qor::win::api;

namespace qor { namespace io { namespace async { namespace win {

	bool PipeConnectOperationImpl::try_start(win32_overlapped_operation_base& operation) noexcept
	{
		BOOL ok = Kernel32::ConnectNamedPipe(reinterpret_cast<HANDLE>(m_pipe->m_handle), operation.get_overlapped());

		if (!ok)
		{
			DWORD errorCode = Kernel32::GetLastError();
			if (errorCode == ERROR_PIPE_CONNECTED)
			{
				// A client connected before ConnectNamedPipe was called.
				// No completion packet is posted, so resume immediately.
				operation.m_errorCode = ERROR_SUCCESS;
				return false;
			}
			if (errorCode != ERROR_IO_PENDING)
			{
				operation.m_errorCode = errorCode;
				return false;
			}
		}
		else if (Kernel32::GetLastError() != ERROR_IO_PENDING)
		{
			// Completed synchronously with no completion packet posted, so
			// resume immediately.
			operation.m_errorCode = ERROR_SUCCESS;
			return false;
		}
		// A handle registered with a completion port posts a completion packet
		// even when ConnectNamedPipe returns TRUE (GetLastError is
		// ERROR_IO_PENDING), so wait for the packet rather than resuming here.

		// Operation will complete asynchronously.
		return true;
	}

	void PipeConnectOperationImpl::cancel(win32_overlapped_operation_base& operation) noexcept
	{
		(void)Kernel32::CancelIoEx(reinterpret_cast<HANDLE>(m_pipe->m_handle), operation.get_overlapped());
	}

	int PipeConnectOperationImpl::get_result(win32_overlapped_operation_base& operation)
	{
		if (operation.m_errorCode != ERROR_SUCCESS)
		{
			return static_cast<int>(operation.m_errorCode);
		}
		return 0;
	}

}}}}//qor::io::async::win
