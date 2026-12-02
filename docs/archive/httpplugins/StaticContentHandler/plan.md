---
Type: Plan
Title: "Static content handler"
Parent: "../plan.md"
Level: 1
Cursor: 2
Items:
  - Title: Implement StaticContentHandler
    Status: Atomic
    Content:
  - Title: Add the httphandlers test suite
    Status: Atomic
    Content:
---

## Goal

Ship the exemplar plugin: a `StaticContentHandler` in `qor_httphandlers` that maps a URL path under its mount to a file under a configured root and returns the file's bytes as the response body.

## Context

From the root plan (`../plan.md`): make `examples/advanced/httpserver` extensible by registering path+verb handlers on the `HTTPProtocol` after creation and before use, dispatching them in `HTTPFilter`, with the exemplar static-content plugin in a new `src/components/httphandlers` component.

Locked decisions this node plans under (promoted to D70–D77): P4/D73 (handler fills the filter's response — status, headers, body — and never touches the pipeline), P5/D74 (prefix mount over a root dir; `%xx` decode; reject `..`/backslash/absolute traversal; directory → `index.html`; MIME by extension with `application/octet-stream` default; 404 on miss; GET only first pass; body served via the response body-source at any size), P7/D76 (the body-source concept carries the file, streamed in budget-sized chunks by the generator), and D69 (one substantial class per file).

Code anchors: the interface it implements is `server/handler/handler.h` (Handler interface and registry node); the component it lives in is `src/components/httphandlers/` (HttpHandlers component node); the body-source concept it uses is `response/bodysource.{h,cpp}` (Filter dispatch node). `HTTPResponse::SetStatus`/`AddHeader`/`SetBodySource` at `response/response.h:40,101` plus the new setter. File size is no longer bounded by the 16 KiB sink window: the generator streams the body source across pumps (D76/D77). Siblings: Handler interface and registry, Filter dispatch, HttpHandlers component, Wire the httpserver example, Tests and build gate.

## Decisions

Inherits P4, P5, P7 (D73, D74, D76) and D69 from the root. The MIME table is a file-static lookup inside `staticcontent.cpp`, not a separate class.

## Implement StaticContentHandler

Create `src/components/httphandlers/staticcontent.{h,cpp}`: `StaticContentHandler` derives from `IHTTPHandler`, constructed with a URL mount prefix and a filesystem root path. `Handle` strips the mount prefix, `%xx`-decodes the remainder, rejects any segment that is `..`, contains a backslash, or is absolute (404 on reject), joins it onto the root, resolves a directory to its `index.html`, and on a readable regular file sets 200, the extension's `Content-Type`, and a `HTTPBodySource` (path + size from the file's `std::filesystem` size) as the body; on miss sets 404. No whole-file string read — the generator streams it (D76). Register it for `GET` only. Add `staticcontent.cpp` to the `qor_httphandlers` `add_library` list.

## Add the httphandlers test suite

Create `test/components/httphandlers/{CMakeLists.txt,test_staticcontent.cpp}` following the `test/components/protocols/http/CMakeLists.txt` pattern, and `add_subdirectory(components/httphandlers)` in `test/CMakeLists.txt`. The suite builds a temp directory with a couple of files and drives `StaticContentHandler::Handle` directly against fresh `HTTPRequest`/`HTTPResponse` objects, asserting: 200 + correct `Content-Type` for a known extension; 404 for a missing file; 404 for a `..` traversal attempt; directory resolves to `index.html`; the mount prefix is stripped before joining.
