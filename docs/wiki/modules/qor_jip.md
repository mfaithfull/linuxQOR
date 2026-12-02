---
Type: WikiPage
PageType: module
Title: "qor_jip"
Target: qor_jip
Status: current
LastVerified: 2026-12-02
Claims: 18
Summary: "The JSON-RPC 2.0 library the build now sees: add_subdirectory(jip) landed at commit:5d30c4c465, the judge is green, and the two filters parse and generate JSON-RPC messages through the qor_jsondata model with a method registry and a JipRpcError handler seam - but the index rows print 5 of the 7 link libraries and a vestigial grammar header survives from the echo shape."
Sources:
  - hook-5d30c4c465-qor_jip
Anchors:
  - { kind: in-tree, path: src/components/protocols/jip, symbol: qor_jip, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/protocols/jip/CMakeLists.txt, symbol: qor_jip, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/protocols/jip/CMakeLists.txt, anchor: commit:5d30c4c465d682bfde0d357358f2afe596e35f58, verified: 2026-12-02 }
  - { kind: in-tree, path: src/components/protocols/jip/jipprotocol.cpp, symbol: JipProtocol::GetAddressFamily, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/protocols/jip/jipservicefilter.cpp, symbol: JipServiceFilter::WriteAcknowledge, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/protocols/jip/jipresponsefilter.h, symbol: JipResponseFilter, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/protocols/jip/qor_jip.cpp, symbol: ThisModule, verified: 2026-11-18 }
Judges:
  - cmake --build cmakebuild --target qor_jip --parallel 8
---

# qor_jip

The target is in the configure tree: `add_subdirectory(jip)` at
`src/components/protocols/CMakeLists.txt:5` (`commit:5d30c4c465`), and
`cmake --build cmakebuild --target qor_jip --parallel 8` is green on 2 Dec 2026 -
`cmakebuild/src/components/protocols/jip/Debug/qor_jip.dll` (1,371,136 bytes) from
5 `.obj`. The folder is 14 files, 1,138 physical lines, and the library is a
JSON-RPC 2.0 server-side filter pair over the `qor_jsondata` model, governed by
D87-D93 (`docs/agent/DECISIONS.md:177-189`).

- Build shape: `set(target qor_jip)` (`CMakeLists.txt:1`); `add_library` names 5
  `.cpp` (`:3-4`) - `qor_jip.cpp jipprotocol.cpp jipresponsefilter.cpp
  jipservicefilter.cpp jipmethodregistry.cpp`; `QOR_JIP` is defined PRIVATE (`:9`);
  the link line names 7 libraries (`:14-15`): `qor_module qor_host qor_current
  qor_sync qor_injection qor_parser qor_jsondata`.
- Framing is self-delimiting (D87): one complete JSON value is one message, and the
  service filter's initial step accepts any JSON value so batch arrays ride through
  too (`jipservicefilter.cpp:34`); the buffer default is 16384 on both filters
  (`jipservicefilter.h:30`, `jipresponsefilter.h:22`) and on the protocol
  (`jipprotocol.h:34`).
- Dispatch is full JSON-RPC 2.0 (D90): `HandleRequest` (`jipservicefilter.cpp:194`)
  sends a top-level array to `HandleBatch` (`:214`, body `:338-386`); a
  non-object, non-array request answers -32600 with id null (`:205`, `:229`); an
  unknown method answers -32601 (`:290`); a handler exception answers -32603
  (`:320`, `:333`).
- A parse error is answered once and closes the connection (D91): -32700 with id
  null (`jipservicefilter.cpp:440`, comment `:80`), and `KeepAlive()`
  (`jipservicefilter.h:37`) is false once that answer is queued (`:34`).
- The handler seam is an exception (D92): `IJipHandler::Handle(JipRequest,
  JipResponse)` (`jiphandler.h:27`); handlers throw `JipRpcError(code, message)`
  (`:33`, ctor `:37`) and the filter catches it into the error object
  (`jipservicefilter.cpp:301`); any other exception becomes -32603.
- The registry is shared and read-only on the hot path: `JipMethodRegistry`
  `AddMethod`/`Lookup` over a `std::map` (`jipmethodregistry.h:26-27`, `:31`), no
  fallback handler so a miss is always -32601 (`:20`); `JipProtocol::AddMethod`
  (`jipprotocol.h:29`, body `jipprotocol.cpp:31`) feeds the registry that
  `GetNewRequestFilter` (`jipprotocol.cpp:36`) injects per connection.
- The id member is validated (D93): an array, object or bool id makes the request
  invalid, answered -32600 with id null (`jipservicefilter.cpp:257`, `:276`).
- The response filter is repaired: `JipResponseFilter` (`jipresponsefilter.h:18`)
  accepts any JSON value including batch array replies (`jipresponsefilter.cpp:26`),
  and `WriteAcknowledge` (`:34`) produces a `JipResponse` (`:91`).
- Dispatch works on the `qor::data::model::json` model, not a jip grammar:
  `FindMember` walks model objects (`jipservicefilter.cpp:171`);
  `jiprequestnode.h` still defines `jipRequestToken` (`:18`) and `RequestNode`
  (`NodeAdapter<JipRequest>`, `:27`) but no TU in `src`, `test` or `examples`
  instantiates it (grep) - `jipservicefilter.h:16` is the only include.
- `JipProtocol` is the factory: `AF_INet` (`jipprotocol.cpp:18`), two filter
  factories (`:36`, `:41`), `AddMethod` (`:31`).
- Bootstrap: `qor_jip.cpp` is 16 lines, `ThisModule()` at `:11`, no `extern "C"`
  wrapper (grep over the folder).
- Guards: `QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_*` in 8 headers, 24 hits, all
  in-folder (grep).
- Consumers exist now: `QORTestJip` - `test/CMakeLists.txt:145`, 6 `.cpp`
  (`test/components/protocols/jip/CMakeLists.txt:5`), links `qor_jip` (`:11`),
  `QORTestJip.exe` built 2 Dec 2026; the `jsonrpcserver` example -
  `examples/advanced/CMakeLists.txt:2`, 4 `.cpp`
  (`examples/advanced/jsonrpcserver/CMakeLists.txt:3`), links `qor_jip` (`:16`),
  `jsonrpcserver.exe` built 2 Dec 2026.
- Index drift survives: `repo_map.md:115` and `deps.dot:135` print 5 of the 7 link
  libraries - `qor_parser qor_jsondata` are absent from both rows; `deps.dot:50`
  lists the target; `purposes.md:94` still says two words, "JIP protocol.";
  `FEATURES.md` has no `qor_jip` row (`qor_echo` appears at `:54`).

## Failure modes

- The judge compiles and links but runs nothing: `QORTestJip` (6 `.cpp` - request
  parse, response gen, dispatch, response filter, integration) exists and links
  `qor_jip`, but the page's single judge does not run it, so green says the filters
  build, never that a JSON-RPC exchange answers.
- The echo-era grammar half is vestigial: `jiprequestnode.h` compiles into no TU
  and `jipservicefilter.h:16` includes it for `JipRequest` alone - dead scaffolding
  that no instrument flags.
- Acting on `repo_map.md:115`'s five libraries instead of the seven at
  `CMakeLists.txt:14-15` drops the `qor_parser`/`qor_jsondata` half of the closure;
  the census reads the CMakeLists, so the row drift is quiet.
- The feature catalog does not know the target: `FEATURES.md` has no row and
  `purposes.md:94` predates the JSON-RPC scope (D88-D93) - a reader of the catalogs
  still sees the two-word stub.

## See also

[[qor_echo]] [[qor_http]] [[qor_parser]] [[qor_jsondata]] [[qor_pipeline]] [[qor_module]]
