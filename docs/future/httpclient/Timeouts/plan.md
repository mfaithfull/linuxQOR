---
Type: Plan
Title: "Timeouts"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Surface a connect timeout on the facade
    Status: Atomic
    Content: "Done: SetConnectTimeout/SetReadTimeout on httpclient.h (0 = no timeout, defaults preserved); connect value re-applies m_client.Configure(..., timeout_sec) so the next Connect uses it; NetworkClient::SetRecvTimeout added (netclient.h/cpp) forwarding to new SocketConnector::SetRecvTimeout (virtual, exported)."
  - Title: Enforce a read deadline in the receive loop
    Status: Atomic
    Content: "Done: Receive() sets connector SetRecvTimeout(readSec,0) + steady_clock deadline; pumps until IsComplete, deadline check before each pump; timed-out recv escalates as a flyer (caught like a failed pump); failed pump past the deadline maps to Error::TimedOut, before it stays ConnectionClosed. Platform fix: winqor Socket::SetRecvTimeout/SetSendTimeout passed a BSD timeval to SO_RCVTIMEO/SO_SNDTIMEO - Windows takes a DWORD milliseconds; corrected in platform/os/windows/io/network/socket.cpp."
  - Title: Test the silent-server timeout
    Status: Atomic
    Content: "Done: silentServerHitsReadTimeout - fixture LoopbackListener::SendNothing() captures the request then holds the connection silent; 1s read timeout returns Error::TimedOut with null response, elapsed asserted in [900,5000) ms."
  - Title: Build and run gate for timeouts
    Status: Atomic
    Content: "Done: QORTestHTTPClient [OK](24/24) exit=0 (silent-server case ~1s); qor_httpclient.dll rebuilt clean."
---

## Goal

A silent or unreachable server cannot hang a call: the facade carries a connect timeout and a read deadline, both reported as `Error::TimedOut`.

## Context

Inherited from the parent plan: .NET-`HttpClient`-shaped REST facade over the qor_http client parts. Locked decisions D62-D69. Sibling items: Promote the prototype; Base address; Verb coverage; Keep-alive/sink re-arm; Result/error model (all land first — `Error::TimedOut` and the receive loop already exist by here); Integration test.

Evidence: only the socket-level `timeout_sec` in `NetworkClient::Configure` exists (`netclient.h:83`); the receive loop from KeepAliveClient pumps until `IsComplete()` with no wall-clock bound; `SocketConnector` already exposes `SetRecvTimeout(readTimeoutSec, readTimeoutuSec)` (seen on `SecureSocketConnector::SetRecvTimeout`, `securesocketconnector.cpp:116`, forwarding to the raw socket).

## Decisions

Inherited: D63, D64, D69.

Local: two knobs — connect timeout (seconds, feeds `NetworkClient::Configure`'s `timeout_sec`) and read timeout (seconds, feeds `SocketConnector::SetRecvTimeout` before the receive loop); both default 0 = no timeout, preserving current behaviour until a caller sets them.

## Surface a connect timeout on the facade

Add `void SetConnectTimeout(time_t seconds)` and `void SetReadTimeout(time_t seconds)` to `httpclient.h`, stored on the facade; the connect value is passed through `Configure`/`Connect`'s `timeout_sec` (`netclient.h:83-84`).

## Enforce a read deadline in the receive loop

In `httpclient.cpp` `Receive()`: before the pump loop, call the connector's `SetRecvTimeout(readSeconds, 0)` when a read timeout is set; a pump that fails or moves 0 units while the deadline has not expired is `ConnectionClosed`, but a recv-timeout expiry maps to `Error::TimedOut`.

## Test the silent-server timeout

Extend `test_httpclient.cpp`: the loopback listener fixture accepts, reads the request, then sends nothing; with a 1s read timeout the call returns `Error::TimedOut` within ~2s wall time.

## Build and run gate for timeouts

`cmake --build cmakebuild --target qor_httpclient QORTestHTTPClient`; run the test. Stop condition: `[OK](n/n) exit=0`.
