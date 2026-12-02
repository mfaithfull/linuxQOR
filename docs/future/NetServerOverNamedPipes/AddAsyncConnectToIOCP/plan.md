---
Type: Plan
Title: "Add async connect to the IOCP layer"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Create PipeConnectOperation
    Status: Atomic
    Content:
  - Title: Add the Connect pure virtual to async::Interface
    Status: Atomic
    Content:
  - Title: Add the fatal-base Connect to Initiator
    Status: Atomic
    Content:
  - Title: Add Connect forwarders to Context and Context::Session
    Status: Atomic
    Content:
  - Title: Implement IOCPInitiator::Connect
    Status: Atomic
    Content:
  - Title: Wire the new operation into winqor_asyncioservice CMake
    Status: Atomic
    Content:
  - Title: Build qor_asyncioservice and winqor_asyncioservice
    Status: Atomic
    Content:
---

## Goal

A `Descriptor`-based, cancellable `Connect` flows through `async::Interface` → `Context`/`Context::Session` → `Initiator` → `IOCPInitiator`, awaiting an overlapped `ConnectNamedPipe`, so the pipe stack rides the same IOCP plumbing as sockets.

## Context

Parent goal: a `qor_pipeserver` component serving pipeline protocols over Windows named pipes on a repaired `io::Pipe` family with IOCP plumbing. Locked decisions (see root `## Decisions`): async-first through the seam; the seam virtual is `Connect(io::Descriptor*, CancellationToken&&)` (user decision 2 Dec 2026); Windows only; Enroll happens after create/open and **before** any seam operation on the handle (the overlapped completion only resumes the awaiting coroutine if the handle is already associated with the IOCP — `iocompletionport.cpp:39-49`, `on_operation_completed` in `overlappedoperation.h:53-75`). Siblings: Repair the winqor Pipe platform class; Complete the framework Pipe contract; Rebuild PipeConnector as a SocketConnector mirror; Build the qor_pipeserver component; Test the pipe stack; Ship a pipe example app.

Facts (verified 2 Dec 2026): `src/framework/io/async/interface.h:26-34` nine pure virtuals (`Bind/Listen/Accept/Read/Write/Send/Recv/Shutdown/Enroll`); `Accept` (L28) takes `io::network::Socket*` — socket-specific. `initiator.h:32-39` eight `IOTask` virtuals, no `Enroll`; `Initiator` is not an `Interface` (independent class), so a non-pure addition breaks no other implementor; `initiator.cpp:19-73` fatal `Error_empty_base_called` idiom per method. `context.h`: `Context` and `Context::Session` are the only `Interface` implementors (verified by grep); `Context` forwarders L68-114 (`co_await m_initiator->X(...)` then `co_return ioResult.status_code`), `Enroll` L116-123; `Context::Session` L126-191 locks `m_access` and forwards to the Context. `types.h:13-23` `Result{ union{ int status_code; unsigned long long result; }; io::Descriptor* ioObject; }`, `IOTask = task<Result>`. Operations: `win32_overlapped_operation<OPERATION>` (overlappedoperation.h:14-79) + `win32_overlapped_operation_cancellable` (overlappedoperationcancellable.h:18-254, `error_operation_aborted = 995`, registers cancellation before `try_start`, calls `OPERATION::cancel`); `acceptop.h`/`socketacceptimpl.cpp` is the cancellable template (`cancel` = `Kernel32::CancelIoEx`); `readop.h`/`readoperationimpl.cpp:12-46` is the handle-generic template (`ReadFile(m_file->m_handle, …, get_overlapped())`, `ERROR_IO_PENDING` → true). `IOCPInitiator` (iocpinitiator.h:50-64) awaits `ReadOperation`/`WriteOperation`; `Accept` L91-99 awaits `SocketAcceptOperationCancellable` and returns `.status_code`. `IOCompletionPort::Enroll` (sync/iocompletionport.cpp:39-49) takes any handle; enroll chain `Context::Enroll → EventProcessor → IOService → IOCP` — reuse as-is, no new code. `Kernel32::ConnectNamedPipe` (kpipe.cpp:35), `CancelIoEx` (kfile.cpp:26-33). `winqor_asyncioservice` CMakeLists L34-35 links `qor_module qor_host qor_injection qor_asyncioservice qor_task qor_error qor_sockets winqor_common winqor_api_winsock2` — `winqor_api_kernel` absent although operations call `Kernel32::*` (works today via transitive link; verify when adding).

## Decisions

- Seam shape locked by user: `Connect(io::Descriptor*, CancellationToken&&)`; socket `Accept` untouched.
- No new read/write operations: `ReadOperation`/`WriteOperation` are already handle-generic.
- Enroll unchanged and ordered: connector/server call `session->Enroll(descriptor)` after create/open and before the seam `Connect`/`Read`/`Write` on that handle, mirroring `Sockets::CreateSocket` (sockets.cpp:70-80).

## Create PipeConnectOperation

Create `src/platform/os/windows/io/async/operations/pipeconnectop.h` and `pipeconnectimpl.cpp` modeled on `acceptop.h`/`socketacceptimpl.cpp`: `PipeConnectOperationImpl(io::Descriptor* pipe)` with `try_start` calling `Kernel32::ConnectNamedPipe(m_pipe->m_handle, operation.get_overlapped())` — `TRUE` (skip completion), `ERROR_IO_PENDING` (await), and `ERROR_PIPE_CONNECTED` (success, skip completion) all treated as connected; `cancel` = `Kernel32::CancelIoEx`; `get_result` returns 0 on success/errorCode otherwise. `PipeConnectOperation` and `PipeConnectOperationCancellable` wrappers. Add the `// doc:` lines to both files (mirror docs may stay unwritten — repo rule: the doc may not exist yet).

## Add the Connect pure virtual to async::Interface

Edit `src/framework/io/async/interface.h`: add `virtual inline task<int> Connect(io::Descriptor* ioDescriptor, CancellationToken&& ct) const = 0;` beside `Accept` (L28). This forces every `Interface` implementor to carry it — only `Context` and `Context::Session` implement `Interface` (verified), so the blast radius is the forwarders item below.

## Add the fatal-base Connect to Initiator

Edit `src/framework/io/async/initiator.h` (declare `virtual IOTask Connect(io::Descriptor*, CancellationToken&&);` in the L32-39 block) and `initiator.cpp` (add the `fatal(Error_empty_base_called)` body in the L19-73 idiom).

## Add Connect forwarders to Context and Context::Session

Edit `src/framework/io/async/context.h`: `Context::Connect` forwarder in the L68-114 idiom (`co_await m_initiator->Connect(...)`, `co_return ioResult.status_code`); `Context::Session::Connect` in the L134-180 idiom (`Lock lock(m_sharedContext.m_access); return m_sharedContext.Connect(...);`).

## Implement IOCPInitiator::Connect

Edit `src/platform/os/windows/io/async/iocpinitiator.h`: `Connect` override awaiting `PipeConnectOperationCancellable(ioDescriptor, std::forward<CancellationToken>(ct))`, `co_return Result{ .status_code = status, .ioObject = ioDescriptor }` mirroring `Accept` (L91-99).

## Wire the new operation into winqor_asyncioservice CMake

Edit `winqor_asyncioservice`'s CMakeLists: add `operations/pipeconnectimpl.cpp` to the `add_library` list; if the build fails on `Kernel32::ConnectNamedPipe`/`CancelIoEx`, add `winqor_api_kernel` to `target_link_libraries`.

## Build qor_asyncioservice and winqor_asyncioservice

Configure + build `qor_asyncioservice` and `winqor_asyncioservice` clean as the gate.
