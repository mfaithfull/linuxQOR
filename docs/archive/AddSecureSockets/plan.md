---
Type: Plan
Title: "Add Secure Sockets"
Parent:
Level: 0
Cursor: 0
Items:
  - Title: Wire OpenSSL into the build
    Status: Refined
    Content: ./WireOpenSSLIntoBuild/plan.md
  - Title: Define the TlsConfig and SecureSocket contract
    Status: Refined
    Content: ./DefineTlsConfigContract/plan.md
  - Title: Implement the SecureSocket TLS transform
    Status: Refined
    Content: ./ImplementSecureSocketTLS/plan.md
  - Title: Prove the TLS handshake over loopback
    Status: Refined
    Content: ./ProveTLSHandshake/plan.md
  - Title: Record the connector integration design
    Status: Atomic
    Content:
---

## Goal

Provide a `SecureSocket` class that extends `qor::io::network::Socket` inside the existing `qor_sockets` library at `src/framework/io/network`, so a TLS-wrapped socket exists before the connector and server layers are touched.

## Context

- Request: plan steps 1 and 2 of the HTTPS design — the OpenSSL dependency and the platform-agnostic secure socket — with the SecureSocket class delivered in `qor_sockets` itself. Discussion points raised by the user: how the class integrates with `qor_socketconnector` (`src/components/io/pipeline/connectors/socketconnector`), and where `TlsConfig` and its data come from.
- `qor_sockets` (`src/framework/io/network/CMakeLists.txt`) is a SHARED lib building `qor_sockets.cpp sockets.cpp socket.cpp address.cpp`, linking `qor_module qor_host qor_current qor_sync qor_platform qor_issue qor_interception qor_asyncioservice` plus `ws2_32` on Windows.
- The framework `Socket` base (`src/framework/io/network/socket.cpp`) is a partial implementation: every operation is a stub returning -1 with the comment "Provide an override implementation specific to your platform". The platform classes `win::Socket` / `lin::Socket` override everything and are registered against the framework type by `TypeRegEntry` / `TypeRegEntryWithParams` (`src/platform/os/windows/io/network/winqor_sockets.cpp:45-46`), so `new_ref<network::Socket>(AF,Type,Proto)` resolves to the platform class.
- The async layer is descriptor-based: `async::Interface::Recv/Send` take `io::Descriptor*` (`src/framework/io/async/interface.h:27-30`); `win::Socket::AsyncReceive` is `ioContext.Recv(this,...)` (`src/platform/os/windows/io/network/socket.cpp:149-152`); `Sockets::CreateSocket` enrolls the raw socket with the io session (`src/platform/os/windows/io/network/sockets.cpp:70-80`). `Socket::ID()` returns the raw handle (`io::Descriptor` union `m_fd`/`m_handle`/`m_socket`).
- Third-party precedent: ANGLE in the root `CMakeLists.txt:25-51` — `find_path`/`find_library` against `3rdparty/angle/angle-x64/{include,lib}` and Program Files, `FATAL_ERROR` with a root-dir hint, wrapped in an `INTERFACE` target. `3rdparty/` holds `angle` and `glad`.
- Dormant OpenSSL code exists: `src/components/io/network/clients/http/sslclientimpl.cpp` (cpp-httplib style, OpenSSL 3.x API — `SSL_CTX_new(TLS_client_method())`, `SSL_get1_peer_certificate`, min TLS 1.2) but is in no CMake build and no `find_package(OpenSSL)` exists anywhere.
- D8: no ctest; the `test/` tree runs its own harness (`test/test_main.cpp`). AGENTS.md: every new `src/` file carries a `// doc: docs/src/<path>` line.

## Decisions

- S1: `SecureSocket` lives in `qor_sockets` and extends `qor::io::network::Socket` as a **decorator**: it holds a `ref_of<Socket>` to an inner platform socket (created via `new_ref<network::Socket>(AF,Type,Proto)` or passed in) and overrides the I/O operations to route plaintext through TLS. It is not a platform subclass; one portable OpenSSL implementation serves both platforms — no SChannel.
- S2: OpenSSL 3.x is the TLS provider, provisioned ANGLE-style: `find_path`/`find_library` + an `INTERFACE` target in the root `CMakeLists.txt`; Windows binaries under `3rdparty/openssl/openssl-x64/{include,lib,bin}`, Linux via system `libssl-dev`. A **DLL package is preferred**: the find block must expose imported targets so the existing `$<TARGET_RUNTIME_DLLS>` POST_BUILD copies (`examples/advanced/httpserver/CMakeLists.txt:29-35`, `test/CMakeLists.txt:109-116`) ship the DLLs beside every executable that links SSL, adding an explicit copy command where one is missing. A static-only package instead links the static libs into `qor_sockets` itself (the SHARED lib embeds OpenSSL; no DLLs to ship) — see W3.
- S3: The enrollment rule — the `SecureSocket` wrapper is **never** enrolled with the io context (it is not a real descriptor); only the inner raw socket is. SecureSocket async operations drive the inner socket's `AsyncReceive`/`AsyncSend` and loop on `WANT_READ`/`WANT_WRITE`.
- S4: `TlsConfig` is a copyable value object in the framework network module (cert chain, private key, ALPN list, min TLS version, verification mode). Its *source* — constructor injection vs a platform subsystem — is an open question settled in the contract plan.
- S5: Connector/pipeline integration is design-only in this tree: the decision is recorded, no `qor_socketconnector` code changes. Wiring `SecureSocket` into `SocketConnector`/`NetworkServer` is a later effort.
- S6: The framework `Socket::Accept(const async::Interface&, Address&)` (`socket.h:37`) is made **virtual** so `SecureSocket` can override the accept path through the base interface; today it is non-virtual and only shadowable, so accept through `ref_of<Socket>` would silently yield a plaintext platform socket.

## Wire OpenSSL into the build

Mirror the ANGLE block: locate OpenSSL headers and `libssl`/`libcrypto` (Windows: `3rdparty/openssl/openssl-x64`, Program Files fallback; Linux: system), fail configure with a `-DOPENSSL_ROOT` hint when missing, wrap the result in an `INTERFACE` target, and link it into `qor_sockets`. Prefer imported targets so the existing `$<TARGET_RUNTIME_DLLS>` copies ship the DLLs beside SSL-using executables; a static-only package links into `qor_sockets` instead (W3). Nothing else compiles against OpenSSL until this lands.

## Define the TlsConfig and SecureSocket contract

The headers that fix the shape: `tlsconfig.h` (the value object) and `securesocket.h` (the decorator's interface — handshake entry points, the overridden I/O set, ALPN result). Settles S4's open question (where the config comes from) with the user and records the contract as D-entries, including the factory/`new_ref` construction route for `SecureSocket`. Also makes the base `Accept(ioContext, addr)` virtual (S6) and adds a `tools/new-guid` fetch tool (guidgenerator.com API) for the `SecureSocket` GUID.

## Implement the SecureSocket TLS transform

`securesocket.cpp`: SSL context creation from `TlsConfig`, the handshake state machine over the inner socket, sync and async plaintext I/O with ciphertext record buffering under the S3 enrollment rule — one `SSL*` whose BIO is swapped between a socket BIO and memory BIOs with `SSL_set_bio` as sync/async use alternates (T1) — `Shutdown` sending `close_notify` before the raw shutdown, and `Accept`/`Connect` producing handshaked `SecureSocket`s.

## Prove the TLS handshake over loopback

A self-signed cert plus a loopback test in the `test/` tree: server `SecureSocket` bind/listen/accept, client `SecureSocket` connect, plaintext echo through both, ALPN asserted. This is the gate that the socket layer works before any connector work starts.

## Record the connector integration design

One decision entry answering the user's discussion point: `SocketConnector` already implements `ISocket` over an owned socket (`socketconnector.h:18`), so a later step swaps the owned socket for a `SecureSocket` (or adds a `SecureSocketConnector` decorator) and `SessionPipeline`/`SocketSource`/`SocketSink` stay untouched; `NetworkServer` gains an optional `TlsConfig` and handshakes after `Accept`. Design record only — no code in this tree.

## Handoff

Execution order is document order: the OpenSSL build wiring first (nothing links until it exists), then the contract (the question to the user gates the headers), then the transform, then the loopback proof. The tree is terminal: every item is `Refined` with a child plan of Atomic items, or Atomic itself. Start with `/implement` on `./WireOpenSSLIntoBuild/plan.md`; the connector wiring named in `## Record the connector integration design` is deliberately outside this tree and needs its own request.
