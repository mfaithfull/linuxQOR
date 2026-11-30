---
Type: Plan
Title: "Define the TlsConfig and SecureSocket contract"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Ask where TlsConfig comes from
    Status: Atomic
    Content:
  - Title: Make the base Accept virtual
    Status: Atomic
    Content:
  - Title: Add a new-GUID fetch tool
    Status: Atomic
    Content:
  - Title: Write tlsconfig.h
    Status: Atomic
    Content:
  - Title: Write securesocket.h
    Status: Atomic
    Content:
  - Title: Record the contract decisions as D-entries
    Status: Atomic
    Content:
---

## Goal

The two headers that fix the shape of the secure socket in `qor_sockets`: `tlsconfig.h` and `securesocket.h`, with the config-source question settled and the contract recorded.

## Context

- Parent goal: provide a `SecureSocket` class extending `qor::io::network::Socket` inside `qor_sockets` at `src/framework/io/network`, before connector/server work.
- Parent decisions inherited: S1 decorator holding a `ref_of<Socket>` inner platform socket, not a platform subclass; S2 OpenSSL 3.x; S3 the wrapper is never enrolled with the io context, only the inner socket; S4 `TlsConfig` is a copyable value object in the framework network module, source open; S5 connector design-only; S6 the base `Accept(ioContext, addr)` becomes virtual (settled here as C3).
- Sibling titles: Wire OpenSSL into the build; Implement the SecureSocket TLS transform; Prove the TLS handshake over loopback; Record the connector integration design.
- The class to extend: `qor::io::network::Socket` (`src/framework/io/network/socket.h:24-62`) — `io::Descriptor` + `ISocket`, virtuals for Bind/Listen/Accept/Connect/Receive/Send/Async*/Shutdown/ID/GetLastError/SetNonBlocking/IsAlive/SetRecvTimeout, exported with `qor_pp_module_interface_gcc(QOR_SOCKETS)`, factory declared `qor_pp_declare_factory_of(io::network::Socket, ExternalFactory)` + a `SocketGUID`.
- Construction route: `new_ref<network::Socket>(AF,Type,Proto)` resolves through the type registry to the platform class (`winqor_sockets.cpp:46`); `SecureSocket` is concrete in `qor_sockets`, so it needs its own `qor_pp_declare_factory_of` + GUID declaration to be `new_ref`-able with parameters, mirroring `socket.h:66-68`.
- `Socket::Accept(ioContext, addr)` (`socket.cpp:34-44`) creates the client socket with `new_ref<network::Socket>(...)` then `ioContext.Enroll(*clientSocket)` — but it is **non-virtual** (`socket.h:37`), so today it can only be shadowed, never overridden through `ref_of<Socket>`. C3 makes it virtual; it is then the point where a `SecureSocket` must create-and-enroll the *inner* socket instead.
- New `src/` files carry a `// doc: docs/src/framework/io/network/<name>.md` line (AGENTS.md).

## Decisions

- C1: `TlsConfig` fields fixed at: certificate chain (PEM path or inline), private key (PEM path or inline, optional passphrase), ALPN protocol list (default `http/1.1`), minimum TLS version (default TLS 1.2), peer-verification mode for the client side. Copyable value object; no OpenSSL types in the header — the OpenSSL context is built in the `.cpp` only.
- C2: `SecureSocket` publishes, beyond the `Socket` override set, `Handshake()`, `HandshakeAsync(const async::Interface&)`, `IsHandshaked()`, `GetNegotiatedProtocol()`; the ctor takes the inner `ref_of<Socket>` plus a `TlsConfig` and a server/client role flag.
- C3: `Socket::Accept(const async::Interface&, Address&)` becomes **virtual** in `socket.h` (implements parent S6); the framework implementation in `socket.cpp:34-44` is unchanged and no platform class overrides it, so `SecureSocket`'s override is the only behavior change.
- C4: The `SecureSocket` GUID comes from `GET https://guidgenerator.com/api/v4?count=1` (JSON `{version, count, uuids:[...]}`), fetched by a new tracked tool `tools/new-guid/` that prints the GUID both as a string and as the C++ `GUID` struct initializer form used at `socket.h:67`; reusable for any later type registration.

## Ask where TlsConfig comes from

Single question to the user (settles S4): (a) constructor-injected value object held by whoever creates the socket (the server workflow would own it) — simplest, matches S1; (b) a `TlsService` subsystem registered on the platform like `Sockets` (`ThePlatform()->AddSubsystem<...>()`), so any layer can ask for the default config; (c) loaded from application configuration. Recommend (a) now, (b) later if the HTTP layer needs it app-wide.

## Make the base Accept virtual

Edit `src/framework/io/network/socket.h:37`: add `virtual` to `Accept(const async::Interface& ioContext, Address& Address)` (C3/S6). The framework implementation in `socket.cpp:34-44` is unchanged and no platform class declares this overload, so no other file is touched.

## Add a new-GUID fetch tool

Create `tools/new-guid/new-guid.ps1` per C4: `GET https://guidgenerator.com/api/v4?count=1`, parse `uuids[0]` from the JSON, print the GUID string and the C++ `GUID` struct initializer (`{0x…, 0x…, 0x…, {0x…, …}}`) in the `socket.h:67` form. Doc at `memory-bank/tools/new-guid/tool.md` (What it does / Contract / Provenance) per `docs/agent/TOOL-FORMAT.md`, plus an index entry in `memory-bank/tools.md` (`UseWhen`: "get one fresh GUID, as a string and as a C++ GUID initializer, for type registration"). Task-neutral args only (`count`, default 1); reports to stdout, writes nothing.

## Write tlsconfig.h

Create `src/framework/io/network/tlsconfig.h` per C1: plain data members, an `enum class Role { Server, Client }` or equivalent, `// doc:` line, no OpenSSL includes.

## Write securesocket.h

Create `src/framework/io/network/securesocket.h` per C2: `class SecureSocket : public Socket` exported with `qor_pp_module_interface_gcc(QOR_SOCKETS)`, the inner-socket member, the override set (Receive/Send/AsyncReceive/AsyncSend/Shutdown/Accept — both overloads, the ioContext one virtual per C3/Connect/ID/GetLastError/SetNonBlocking/IsAlive/SetRecvTimeout), handshake entry points, and the `qor_pp_declare_factory_of` + GUID block mirroring `socket.h:66-68`, the GUID value taken from the `tools/new-guid` tool (C4).

## Record the contract decisions as D-entries

Append D-entries to `docs/agent/DECISIONS.md` (and its index) for C1, C2, C3, C4 and the settled config source, so the implementation and later connector plans inherit them.
