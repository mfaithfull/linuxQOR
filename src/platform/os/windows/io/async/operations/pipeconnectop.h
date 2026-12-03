// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/async/operations/pipeconnectop.md

#ifndef QOR_PP_H_OS_WINDOWS_FRAMEWORK_ASYNCIOSERVICE_IOCP_PIPECONNECTOP
#define QOR_PP_H_OS_WINDOWS_FRAMEWORK_ASYNCIOSERVICE_IOCP_PIPECONNECTOP

#include <system_error>
#include <coroutine>
#include "overlappedoperationcancellable.h"
#include "overlappedoperation.h"
#include "src/framework/parallel/task/cancellation/cancellationtoken.h"
#include "src/framework/io/network/socket.h"

namespace qor { namespace io { namespace async { namespace win {

	class PipeConnectOperationImpl
	{
	public:

		PipeConnectOperationImpl(io::Descriptor* pipe) noexcept
			: m_pipe(pipe)
		{ }

		bool try_start(win32_overlapped_operation_base& operation) noexcept;
		void cancel(win32_overlapped_operation_base& operation) noexcept;
		int get_result(win32_overlapped_operation_base& operation);

	private:

		io::Descriptor* m_pipe;

	};

	class PipeConnectOperation : public win32_overlapped_operation<PipeConnectOperation>
	{
		friend class win32_overlapped_operation<PipeConnectOperation>;

	public:

		PipeConnectOperation(io::Descriptor* pipe) noexcept
			: m_impl(pipe)
		{ }

	private:

		bool try_start() noexcept { return m_impl.try_start(*this); }
		int get_result() { return m_impl.get_result(*this); }

		PipeConnectOperationImpl m_impl;
	};

	class PipeConnectOperationCancellable : public win32_overlapped_operation_cancellable<PipeConnectOperationCancellable>
	{
		friend class win32_overlapped_operation_cancellable<PipeConnectOperationCancellable>;

	public:

		PipeConnectOperationCancellable(
			io::Descriptor* pipe,
			CancellationToken&& ct) noexcept :
			win32_overlapped_operation_cancellable<PipeConnectOperationCancellable>(std::move(ct)), m_impl(pipe)
		{ }

	private:

		bool try_start() noexcept { return m_impl.try_start(*this); }
		void cancel() noexcept { m_impl.cancel(*this); }
		int get_result() { return m_impl.get_result(*this); }

		PipeConnectOperationImpl m_impl;

	};

}}}}//qor::io::async::win

#endif//QOR_PP_H_OS_WINDOWS_FRAMEWORK_ASYNCIOSERVICE_IOCP_PIPECONNECTOP
