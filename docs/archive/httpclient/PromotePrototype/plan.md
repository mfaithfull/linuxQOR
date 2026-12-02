---
Type: Plan
Title: "Promote the curlike prototype to a built component"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Delete the dead cpp-httplib port tree
    Status: Atomic
    Content:
  - Title: Write the module singleton qor_httpclient.cpp
    Status: Atomic
    Content:
  - Title: Write the facade header httpclient.h
    Status: Atomic
    Content:
  - Title: Write the facade implementation httpclient.cpp
    Status: Atomic
    Content:
  - Title: Write the module CMakeLists and register the subdirectory
    Status: Atomic
    Content:
  - Title: Switch curlike to link the module
    Status: Atomic
    Content:
  - Title: Build gate for qor_httpclient and curlike
    Status: Atomic
    Content:
---

## Goal

`qor_httpclient` exists as a built SHARED module at `src/components/io/network/clients/http/` carrying the prototype's shape (host/port ctor, `Send`/`Receive`, GET), and the `curlike` example links it instead of carrying its own copy.

## Context

Inherited from the parent plan (`docs/future/httpclient/plan.md`): give qor a .NET-`HttpClient`-shaped REST facade over the existing qor_http client parts. Locked decisions D62-D69 (`docs/agent/DECISIONS.md`). Sibling items: Base address; Verb coverage; Keep-alive/sink re-arm; Result/error model; Timeouts; Integration test.

Evidence: prototype at `examples/experimental/curlike/httpclient.{h,cpp}` (ctor wiring `httpclient.cpp:29-42`, `Send`/`Receive` `:49-68`, GET overloads `httpclient.h:53-148`); dead port at `src/components/io/network/clients/http/` (12 files, unbuilt — `clients/CMakeLists.txt` holds only `#add_subdirectory(socket)`); `clients/` is already registered at `src/components/io/network/CMakeLists.txt:2`. Module recipe: `docs/agent/add_module.md` (singleton §3, export gotcha §4, CMake §2). `qor_netclient` is SHARED (`src/components/io/network/client/CMakeLists.txt:4`).

## Decisions

Inherited: D62 (module home, links `qor_http` + `qor_netclient`), D66 (delete dead port), D67 (drop the deferred ContentReceiver/ResponseHandler/DownloadProgress params from the GET overloads), D69 (one class per file).

Local: the facade class lives in namespace `qor::io::network::clients`, exported with `qor_pp_module_interface(QOR_HTTPCLIENT)`; `Receive()` returns `ref_of<HTTPResponse>::type` (the prototype returned by value). This pass keeps the prototype's host/port ctor and bool `Send` — the base-URL ctor and `Result` arrive in the BaseAddress and ResultErrorModel siblings.

## Delete the dead cpp-httplib port tree

Delete all 12 files under `src/components/io/network/clients/http/` (client.{h,cpp}, clientimpl.{h,cpp}, clientimpldetails.h, sslclientimpl.cpp, sslclient.h, httpsocketclient.{h,cpp}, protohttpclient.{h,cpp}, text.h, CMakeLists.txt) per D66. Before deleting, capture the `Error` enum vocabulary reference from `client.h:51-53` into the ResultErrorModel plan narrative if not already noted.

Done 28 Nov 2026: the 12 port sources + their `CMakeLists.txt` (13 files) deleted; `qor_httpclient.cpp` kept — it is the module singleton, not port code, and already matches the `add_module.md` §3 template with the right name string. The `Error` enum was only forward-declared at `client.h:51-53` (definition lived in the already-deleted `protocols/http/result.h`); the values the port used are now captured in the ResultErrorModel Context. Note: `examples/experimental/testclient` (unbuilt, unregistered) still includes the deleted `httpsocketclient.h` — a dead consumer of the deleted port, left in place.

## Write the module singleton qor_httpclient.cpp

Copy the `add_module.md` §3 template verbatim into `src/components/io/network/clients/http/qor_httpclient.cpp`, name string "Querysoft Open Runtime: HTTP Client Module".

## Write the facade header httpclient.h

New `httpclient.h` in the module dir: class `HTTPClient` in `qor::io::network::clients`, moved from `curlike/httpclient.h`. Keep: ctor `(host, port)`, `Send(ref_of<HTTPRequest>)`, `Receive()`, `Configure`, GET overloads trimmed to the D67 set — `(path)`, `(path, headers)`, `(path, params, headers)` — dropping the ContentReceiver/ResponseHandler/DownloadProgress params. Members as in the prototype: `NetworkClient`, two `ByteBuffer`s, `HTTPSource`, `HTTPSink`. Add the `// doc: docs/src/components/io/network/clients/http/httpclient.md` line after the license header.

## Write the facade implementation httpclient.cpp

Adapt `curlike/httpclient.cpp:29-68` into the module dir: buffer sizing from `HTTPProtocol::GetRequestBufferSize/GetResponseBufferSize`, `SetSource`/`SetSink`/`SetProtocol`/`Configure` wiring, `Send` (SetRequest + `m_client.Send()`), `Receive` (return `m_sink.GetResponse()` ref; the fake-failure response stays until ResultErrorModel, marked TODO).

## Write the module CMakeLists and register the subdirectory

New `CMakeLists.txt` per `add_module.md` §2: `add_library(qor_httpclient SHARED qor_httpclient.cpp httpclient.cpp)`, `QOR_HTTPCLIENT` + version defines, links `qor_http qor_netclient qor_module qor_host qor_current qor_sync qor_injection qor_pipeline qor_sockets qor_socketconnector qor_error qor_log`. In `clients/CMakeLists.txt` replace `#add_subdirectory(socket)` with `add_subdirectory(http)` (leave `socket` commented — it stays unbuilt).

## Switch curlike to link the module

Delete `examples/experimental/curlike/httpclient.{h,cpp}`; point its include at the module header; add `qor_httpclient` to `qor_libraries` in `curlike/CMakeLists.txt`; adjust `main.cpp`/`workflow.cpp` for the namespace and the `Receive()` ref return.

Done 28 Nov 2026: prototype copies deleted; `workflow.h` includes the module header and declares the member as `qor::io::network::clients::HTTPClient`; `qor_httpclient` added to `qor_libraries`; `main.cpp`/`workflow.cpp` needed no change (the `Get()` result was already discarded). `curlike` was not registered anywhere, so `add_subdirectory(curlike)` added to `examples/experimental/CMakeLists.txt` — required for the build gate to find the target.

## Build gate for qor_httpclient and curlike

`cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_httpclient curlike`. Stop condition: both targets build with 0 errors; `qor_httpclient.dll` + import lib exist; no LNK1104 (export gotcha §4 satisfied by the `qor_pp_module_interface` class).

Done 28 Nov 2026: gate PASSED — `qor_httpclient.dll` + `qor_httpclient.lib` (import lib, no LNK1104) and `curlike.exe` build with 0 errors. Integration fix required: the facade TU needs both `sink.h` (client) and `protocol.h` (which pulls the server filter), and qor_http's public headers collided — the responseparser token **class** `http::response` (`responsetoken.h:20`) blocked the responsegenerator **namespace** `http::response` (`context.h:13`, C2757). Fixed by renaming the namespace to `http::responsegenerator` (matches its folder; the snake_case token classes keep their convention): `responsegenerator/{context.h,state.h,responsegenerator.h,responsegenerator.cpp}`, consumer `httpservicefilter.cpp:184`, test `test_httpresponsegen.cpp`, doc `docs/src/.../responsegenerator/context.md`. All six `QORTestHTTP*` targets rebuilt and pass as regression.
