---
Type: Plan
Title: "Implement the SecureSocket TLS transform"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Build the SSL context from TlsConfig
    Status: Atomic
    Content:
  - Title: Implement the handshake state machine
    Status: Atomic
    Content:
  - Title: Implement sync plaintext I/O and close
    Status: Atomic
    Content:
  - Title: Implement async plaintext I/O
    Status: Atomic
    Content:
  - Title: Implement Accept and Connect
    Status: Atomic
    Content:
  - Title: Add the new sources to the qor_sockets CMakeLists
    Status: Atomic
    Content:
---

## Goal

`securesocket.cpp` makes `SecureSocket` a working TLS decorator: context, handshake, plaintext sync/async I/O, close_notify, and accept/connect — all over the inner platform socket.

## Context

- Parent goal: provide a `SecureSocket` class extending `qor::io::network::Socket` inside `qor_sockets` at `src/framework/io/network`, before connector/server work.
- Parent decisions inherited: S1 decorator holding a `ref_of<Socket>` inner platform socket; S2 OpenSSL 3.x; S3 the wrapper is never enrolled with the io context, only the inner socket, and async ops loop on `WANT_READ`/`WANT_WRITE`; S4 `TlsConfig` value object; S5 connector design-only.
- Contract decisions inherited from the sibling plan: C1 `TlsConfig` fields (cert/key PEM, ALPN list default `http/1.1`, min TLS 1.2, verification mode; no OpenSSL types in headers); C2 `SecureSocket` publishes `Handshake()`, `HandshakeAsync(ioContext)`, `IsHandshaked()`, `GetNegotiatedProtocol()`, ctor takes inner `ref_of<Socket>` + `TlsConfig` + role; C3 the base `Accept(ioContext, addr)` is virtual, so `SecureSocket`'s accept override is real; C4 the GUID came from `tools/new-guid`.
- Sibling titles: Wire OpenSSL into the build; Define the TlsConfig and SecureSocket contract; Prove the TLS handshake over loopback; Record the connector integration design.
- The inner socket's raw handle is `m_innerSocket->ID()` (`io::Descriptor` union); `SSL_set_fd` accepts it on both platforms (Windows `SOCKET` casts to `int`). The async path detaches it with `SSL_set_bio` in favor of the memory-BIO pair and restores it afterwards (T1).
- The inner socket is already io-session-enrolled when created via `Sockets::CreateSocket` (`src/platform/os/windows/io/network/sockets.cpp:70-80`); the framework `Socket::Accept` enrolls the client socket (`socket.cpp:42`) — SecureSocket's Accept must enroll the inner socket, never the wrapper (S3).
- The inner socket's own `AsyncReceive`/`AsyncSend` are the coroutine entry points into the io context (`win::Socket::AsyncReceive` = `ioContext.Recv(this,...)`); the TLS layer buffers ciphertext between plaintext requests because record boundaries and lengths differ.

## Decisions

- T1: One `SSL*` per socket; its BIO is swapped with `SSL_set_bio` as the paths alternate — a socket BIO (`SSL_set_fd`) for the handshake and sync path, a memory-BIO pair fed by the inner socket's async ops for the async path, so no OpenSSL call ever blocks on a non-blocking socket. A socket may need more than one BIO over its lifetime: not every `Socket` operation has an async form on every platform (e.g. no async `Listen`), so sync and async use of the same socket must both work.
- T2: A failed handshake is reported through the existing issue facility (`serious(...)`) and returns the socket not-alive; TLS error codes are mapped to distinct messages from socket error codes.

## Build the SSL context from TlsConfig

In `src/framework/io/network/securesocket.cpp`: `SSL_CTX_new(TLS_server_method()/TLS_client_method())` by role, `SSL_CTX_set_min_proto_version`, `SSL_CTX_use_certificate_chain_file` / `SSL_CTX_use_PrivateKey_file`, ALPN server selection callback advertising the `TlsConfig` list, client verification per the config mode; one `SSL*` per socket, its BIO per T1 — `SSL_set_fd` at creation, swapped with `SSL_set_bio` when the async path takes over.

## Implement the handshake state machine

`Handshake()` / `HandshakeAsync(ioContext)`: `SSL_connect`/`SSL_accept` with the `WANT_READ`/`WANT_WRITE` retry loop — sync path retries directly, async path co_awaits the inner socket's `AsyncReceive`/`AsyncSend` between attempts; on success record the negotiated ALPN protocol.

## Implement sync plaintext I/O and close

`Receive`/`Send` via `SSL_read`/`SSL_write` with the same WANT loops; `Shutdown(how)` sends `SSL_shutdown` (close_notify) before delegating to the inner socket's `Shutdown`; `ID`, `GetLastError`, `SetNonBlocking`, `IsAlive`, `SetRecvTimeout` forward to the inner socket.

## Implement async plaintext I/O

`AsyncReceive`/`AsyncSend` coroutines per T1: ciphertext in/out buffers, inner async ops for the raw transport, WANT-loop resumption, honoring the inner socket's recv-timeout as the idle bound; the SSL's BIO is swapped to the memory-BIO pair with `SSL_set_bio` on entry and back to the socket BIO when the op completes; the wrapper itself is never passed to `Enroll` (S3).

## Implement Accept and Connect

`Connect(addr)`: inner `Connect`, then client handshake. `Accept(addr)` / `Accept(ioContext, addr)`: inner accept (enroll the inner client socket, not the wrapper), construct a `SecureSocket` over it sharing the listening socket's `TlsConfig`, run the server handshake, return the `ref_of<Socket>`; a failed handshake returns a not-alive socket.

## Add the new sources to the qor_sockets CMakeLists

Edit `src/framework/io/network/CMakeLists.txt:4`: add `securesocket.cpp` to the `add_library` source list (`tlsconfig.h`/`securesocket.h` are headers, no entry needed).
