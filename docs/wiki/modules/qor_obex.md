---
Type: WikiPage
PageType: module
Title: "qor_obex"
Target: qor_obex
Status: current
LastVerified: 2026-12-14
Claims: 11
Summary: "The OBEX protocol module: a transport-agnostic pipeline Protocol (ObExProtocol) whose ObExServiceFilter parses OBEX headers and dispatches opcodes against an IOBexHandler seam, with UTF-16BE text headers and sanitised SETPATH names - consumed by the QORTestObex suite and the obexserver example over qor_netserver and qor_bthdeviceservice."
Anchors:
  - { kind: in-tree, path: src/components/protocols/obex/CMakeLists.txt, symbol: qor_obex, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/protocols/obex/CMakeLists.txt, anchor: commit:ef852453fdb6f375d32c9e43fa4cfcd6109e23dc, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/protocols/CMakeLists.txt, symbol: add_subdirectory, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/protocols/obex/obexprotocol.h, symbol: ObExProtocol, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/protocols/obex/obexservicefilter.h, symbol: ObExServiceFilter, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/protocols/obex/obexhandler.h, symbol: IOBexHandler, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/protocols/obex/obexheaders.h, symbol: ObExHeader, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/protocols/obex/obexrequest.h, symbol: ObExRequest, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/protocols/obex/obexresponse.h, symbol: ObExResponse, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/protocols/obex/qor_obex.cpp, symbol: ThisModule, verified: 2026-12-14 }
  - { kind: in-tree, path: test/components/protocols/obex/CMakeLists.txt, symbol: QORTestObex, verified: 2026-12-14 }
  - { kind: in-tree, path: examples/advanced/obexserver/CMakeLists.txt, symbol: qor_obex, verified: 2026-12-14 }
Sources:
  - hook-ef852453fd-qor_obex
Judges:
  - cmake --build cmakebuild --target qor_obex --parallel 8
  - cmake --build cmakebuild --target QORTestObex --parallel 8
---

# qor_obex

The OBEX protocol module, "modelled on the JIP module and the pipeline architecture" and
transport-agnostic - its `purpose.md` (9 lines) names RFCOMM, BTH, pipes and TCP as carriers and
states plainly: "The Bluetooth server transport is a separate concern and is not part of this
module." The folder is 12 files, 1,282 physical lines.

- The library declaration is a 13-line `CMakeLists.txt`: `set(target qor_obex)` (`:1`),
  `add_library(${target} SHARED qor_obex.cpp obexprotocol.cpp obexservicefilter.cpp
  obexheaders.cpp)` (`:3`) - four TUs - stamping `QOR_OBEX` (`:8`) and linking `qor_module qor_host
  qor_current qor_sync qor_injection qor_pipeline` (`:13`). It is configured:
  `src/components/protocols/CMakeLists.txt:6` adds `obex`, alongside echo, uri, yaml, http and jip.
- The protocol is a stateless factory: `ObExProtocol : public qor::pipeline::Protocol`
  (`obexprotocol.h:26`) answers the transport question for the pipeline - `GetAddressFamily()` returns
  `AF_Bth` (`obexprotocol.cpp:15-18`), `FramingType()` `Sock_Stream` (`:20-23`), `ProtocolType()`
  `BTHProto_RFCOMM` (`:25-28`) - and `GetNewRequestFilter()` returns
  `new_ref<ObExServiceFilter>(GetRequestBufferSize(), m_handler)` (`:45-48`). A handler is registered
  through `AddHandler` (`obexprotocol.h:41`) before the pipeline runs; the header comment (`:14-24`)
  notes the family is informational until the AF_BTH socket layer exists, that the module never touches
  sockets itself, and that there is no separate response filter for the first cut.
- The parser is `ObExServiceFilter : public qor::pipeline::InlineFilter<qor::byte>`
  (`obexservicefilter.h:25`), constructed with `itemCount = 16384` and a handler defaulting to the
  interface instance (`:31`), overriding `WriteAcknowledge` (`:33`, impl `obexservicefilter.cpp:108`).
  It narrows wide names with `NarrowName` (non-ASCII to '?', `obexservicefilter.cpp:18-27`) and
  sanitises each SETPATH element with `SanitiseElement` (`:31-44`, used at `:447`) - stripping `/` and
  `\` and rejecting empty, `.` and `..` so a name cannot escape the handler's root.
- The handler seam is `IOBexHandler` (`obexhandler.h:24`): per-opcode virtuals with standardised
  defaults rather than a name-keyed registry (comment `:16-22`) - `HandlePut` defaults to `0xC5` Method
  Not Allowed (`:34-37`) and `HandleGet` to `0xC4` Not Found, so an unimplemented opcode answers with a
  defined status instead of failing.
- The wire types are plain structs: `ObExHeader` (`obexheaders.h:20`) with an `Encoding` of
  `Text`/`Bytes`/`OneByte`/`FourByte` (`:22`), and the `obexheader` opcode constants (`:34-45` - Count
  `0xC0`, Name `0x01`, Type `0x42`, Length `0xC3`, TimeText `0x44`, TimeFour `0xC4`, Description
  `0x05`, Target `0x46`, Body `0x48`, EndOfBody `0x49`, Who `0x4A`, ConnectionId `0xCB`). Encoding is
  read from the header's high bits - `GetEncoding` shifts `hi >> 6` (`obexheaders.cpp:12-21`) - text
  headers decode as UTF-16BE (`DecodeText` `:25-39`) and re-encode the same way (`EncodeText` `:42+`).
- The request and response carry the parsed fields: `ObExRequest` (`obexrequest.h:21`) keeps the opcode
  (low 6 bits), final flag, headers and body chunk, with `GetName()` (`:28-32`), `GetType()` (`:34-47`)
  and `GetLength()` (`:49+`); `ObExResponse` (`obexresponse.h:20`) carries `responseCode{0xA0}`, headers
  and body.
- Two consumers exercise it: the `QORTestObex` suite (`test/components/protocols/obex/CMakeLists.txt:1`,
  sources `test_main.cpp`, `test_obexheaders.cpp` and `test_obexdispatch.cpp`, linking `qor_obex`; added
  unconditionally at `test/CMakeLists.txt:144`) and the `obexserver` example
  (`examples/advanced/obexserver`, added by `0baf8149`) whose link line pairs `qor_netserver qor_obex
  qor_bthdeviceservice` (`CMakeLists.txt:17`) with `winqor_sockets ... winqor_bluetooth` (`:20`) - the
  worked transport that advertises the OBEX service over Bluetooth device discovery.
- Bootstrap: `ThisModule` (`qor_obex.cpp:11-15`) returns the Module "Querysoft Open Runtime: OBEX
  Protocol Module"; the source carries the `// doc:` marker at `:3`, and seven source docs sit under
  `docs/src/components/protocols/obex/`.
- Folder: 12 files, 1,282 physical lines - four declared TUs 866 (`qor_obex.cpp` 15,
  `obexprotocol.cpp` 50, `obexservicefilter.cpp` 631, `obexheaders.cpp` 170), six headers 394
  (`obexhandler.h` 100, `obexheaders.h` 66, `obexprotocol.h` 51, `obexrequest.h` 64, `obexresponse.h`
  29, `obexservicefilter.h` 84), `CMakeLists.txt` 13 and `purpose.md` 9.
- The design rationale lives in the archive, not the tree: `docs/archive/obex_protocol_design.md` (the
  packet format, opcode and response-code tables, header encoding and the chosen module structure) and
  `docs/archive/bth_socket_design.md`, both moved there by `bb7474cb`.

## Failure modes

- The module answers no transport question itself: it never opens a socket, so the OBEX-over-Bluetooth
  path lives entirely in the example (`obexserver` over `qor_netserver` and `qor_bthdeviceservice`). A
  break in that transport is invisible to this lib's build - the judge compiles the protocol, not the
  server that carries it.
- The handler defaults are silent: an opcode the implementation forgets still returns a defined status
  (`HandlePut` -> `0xC5`, `HandleGet` -> `0xC4`, `obexhandler.h:34-37`) rather than an error, so an
  incomplete handler compiles, links and serves - the gap surfaces only as unexpected protocol statuses.

## See also

[[qor_pipeline]] [[qor_jip]] [[qor_netserver]] [[qor_sockets]] [[qor_bthdeviceservice]]
[[qor_module]] [[qor_host]] [[qor_injection]] [[qor_current]] [[qor_sync]] [[qor_workflow]]