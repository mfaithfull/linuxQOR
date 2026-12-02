---
Type: Plan
Title: "Complete the framework Pipe contract"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Add Connect/Disconnect virtuals and the 3-arg Open to pipe.h
    Status: Atomic
    Content:
  - Title: Implement the virtuals and Open overload in pipe.cpp
    Status: Atomic
    Content:
  - Title: Settle ipipe.h as the linker-probe header
    Status: Atomic
    Content:
  - Title: Mirror docs for the framework pipe sources
    Status: Atomic
    Content:
  - Title: Build qor_filesystem and winqor_filesystem
    Status: Atomic
    Content:
---

## Goal

`qor::io::Pipe` carries the portable connect/accept-shaped virtuals the connector and server need, a `File::Open`-shaped 3-arg factory entry point, `ipipe.h` has a settled purpose, and the framework pipe sources carry their doc lines.

## Context

Parent goal: a `qor_pipeserver` component serving pipeline protocols over Windows named pipes on a repaired `io::Pipe` family with IOCP plumbing. Locked decisions (see root `## Decisions`): named pipes not AF_UNIX; async-first through the seam (`Connect(Descriptor*, CancellationToken&&)`); Windows only; single factory shape `(const string_t&, int openFor, int withFlags)` registered by the platform plan (the type registry keys one factory per base GUID, `typeregentry.h:57`); the `Index` carries the full `\\.\pipe\<name>` path and `win::Pipe` uses the name as-is. Siblings: Repair the winqor Pipe platform class; Add async connect to the IOCP layer; Rebuild PipeConnector as a SocketConnector mirror; Build the qor_pipeserver component; Test the pipe stack; Ship a pipe example app.

Facts (verified 2 Dec 2026): `src/framework/io/filesystem/pipe/pipe.h` (48 lines): `class qor_pp_module_interface(QOR_FILESYSTEM) Pipe : public Descriptor` (L16); ctors L20-27 (`Pipe()`, `Pipe(int fd)`, `Pipe(const Descriptor&)`, `Pipe(const Pipe&)`, `Pipe(const Index&)`, `Pipe(const Index&, eType)`); virtuals L29-32 `AsyncRead/AsyncWrite(const async::Interface&, byte*, size_t, off_t)` + `Read/Write(byte*, size_t, int64_t offset = -1)`; `static ref_of<Pipe>::type Open(const Index&)` L34; `qor_pp_declare_factory_of(io::Pipe, ExternalFactory)` L42; `PipeGUID` L43-44. `pipe.cpp` (70 lines): `Open` → `new_ref<Pipe>(index)` (L10-13) — one arg, cannot drive the 3-param registry entry; four `serious("Empty base implementation.")` stubs L46-68; `AsyncRead/AsyncWrite` base stubs are overridden by `win::Pipe` (which forwards to `ioContext.Read/Write`), so the async path needs no framework change. `ipipe.h` (35 lines): declares `ImplementsPipe()` (L18-24) — the `qor_pp_module_requires(_X)` probe (`configuration.h:35`) — plus an empty `qor::io::filesystem` namespace block (L28-31); the probe body already exists in `winqor_filesystem`'s pipe.cpp:20. No `purpose.md`/`status.md` in the folder; no `// doc:` lines; `docs/src/framework/io/filesystem/` does not exist. `qor_filesystem` compiles `pipe/pipe.cpp` (filesystem CMakeLists L4-7) and links no async library (L17) — keep it that way: the `Async*` forwarders take the `async::Interface` by reference, header-only use. Template: `File::Open(const Index&, int openFor, int withFlags)` → `new_ref<File>(index, openFor, withFlags)` (file.cpp:10-13). `string_t = std::basic_string<char_t>`, `wchar_t` on Windows Unicode (`configuration.h:48,68`); `Index::ToString()` returns `std::string` (fileindex.h:44).

## Decisions

- Keep `ipipe.h` as the linker-probe header (it is the `ImplementsPipe()` declaration the `qor_pp_module_requires(Pipe)` idiom needs, mirroring `ifile.h`); delete only the empty `qor::io::filesystem` namespace block and fix the stale comments.
- Portable virtuals added to `io::Pipe`: `virtual bool Connect();` and `virtual bool Disconnect();` with `serious()` base bodies — the async connect itself stays on the `async::Interface` seam (sibling plan), not on `Pipe`. `win::Pipe` already implements `Disconnect()` (pipe.cpp:94-97); the platform plan adds only `Connect()`.
- Framework `pipe.h` defines the client-role bit as a portable constant (`static constexpr unsigned long cClientOpen = 0x00000010;` — pick a value colliding with no `WithFlags` bit nor win pipe flag) so the connector can select the client open without including platform headers; `win::Pipe::Flags::Client` carries the same value.
- Replace the 1-arg `Pipe::Open(const Index&)` with `Open(const Index&, int openFor, int withFlags)` mirroring `File::Open` (file.cpp:10-13): the 1-arg form cannot drive the 3-param registry entry and has no callers. The overload converts `index.ToString()` (`std::string`) to `string_t` (`wchar_t`-based on Windows Unicode) before `new_ref<Pipe>(name, openFor, withFlags)`.
- The `Index` for a pipe carries the full `\\.\pipe\<name>` path (built from `Path` + fileName); if `Path`/`Index` mangles or rejects the `\\.\pipe\` root, add the validation carve-out in the Windows filesystem layer (user decision 2 Dec 2026).
- No new `Pipe` virtuals for create/open beyond the `Open` overload: the registry factory (platform plan) plus `Open(Index, int, int)` cover construction.

## Add Connect/Disconnect virtuals and the 3-arg Open to pipe.h

Edit `src/framework/io/filesystem/pipe/pipe.h`: declare `virtual bool Connect();` and `virtual bool Disconnect();` in the L29-32 block; replace `static ref_of<Pipe>::type Open(const Index&)` (L34) with `static ref_of<Pipe>::type Open(const filesystem::Index& index, int openFor, int withFlags);`; add the `cClientOpen` constant per the Decisions; add the `// doc:` line.

## Implement the virtuals and Open overload in pipe.cpp

Edit `src/framework/io/filesystem/pipe/pipe.cpp`: add `serious("Empty base implementation.")` bodies for `Connect`/`Disconnect` in the L46-68 idiom; replace the 1-arg `Open` (L10-13) with the 3-arg overload calling `new_ref<Pipe>(string_t(index.ToString()), openFor, withFlags)` (conversion per the Decisions); add the `// doc:` line.

## Settle ipipe.h as the linker-probe header

Edit `src/framework/io/filesystem/pipe/ipipe.h`: delete the empty `qor::io::filesystem` namespace block (L28-31), fix the header-guard/comment drift so it reads as the `ImplementsPipe()` probe for `qor_pp_module_requires(Pipe)`, mirroring `file/ifile.h`; add the `// doc:` line.

## Mirror docs for the framework pipe sources

Create the mirror docs under `docs/src/framework/io/filesystem/pipe/` (tree does not exist yet) for `pipe.md`, `pipe.cpp.md` and `ipipe.md`, recording the contract: `Descriptor`-derived, factory + `PipeGUID`, `serious()` idiom, `Async*` forwarders, the 3-arg `Open` and the `\\.\pipe\`-prefixed `Index` convention.

## Build qor_filesystem and winqor_filesystem

Configure + build `qor_filesystem` and `winqor_filesystem` clean as the gate for this plan (after the platform plan's registration lands, `new_ref<io::Pipe>(name, openFor, withFlags)` must resolve through the registry).
