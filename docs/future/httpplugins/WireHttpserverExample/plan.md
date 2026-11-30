---
Type: Plan
Title: "Wire the httpserver example"
Parent: "../plan.md"
Level: 1
Cursor: 4
Items:
  - Title: Register handlers on the protocols in main
    Status: Atomic
    Content:
  - Title: Add the webroot directory and CMake define
    Status: Atomic
    Content:
  - Title: Link qor_httphandlers in the example
    Status: Atomic
    Content:
  - Title: Smoke-run the server
    Status: Atomic
    Content:
---

## Goal

Make `examples/advanced/httpserver` the demonstration of the seam: register the static handler and an example-local redirect handler on each `HTTPProtocol` between construction and server hand-off, serving from a new `webroot/`.

## Context

From the root plan (`../plan.md`): make `examples/advanced/httpserver` extensible by registering path+verb handlers on the `HTTPProtocol` after creation and before use, dispatching them in `HTTPFilter`, with the exemplar static-content plugin in a new `src/components/httphandlers` component.

Locked decisions this node plans under: P2 (registration is construction-time setup on the protocol, before the first accept) and P6 (the example registers the component's `StaticContentHandler` at `/` over `webroot/`, plus a small example-local redirect handler implementing `IHTTPHandler` that replaces the hardcoded `/redirect` branch).

Code anchors: `examples/advanced/httpserver/main.cpp:43-44` builds the two `new_ref<HTTPProtocol>` objects and only then hands them to the `NetworkServer`s — that gap is the registration point. The redirect behaviour being replaced is `httpservicefilter.cpp:151-165` (scheme-aware `Location:` from the `Host` header). The example's link set is `examples/advanced/httpserver/CMakeLists.txt:14-17`; the TLS dir define at `:12` is the model for a webroot define. Siblings: Handler interface and registry, Filter dispatch, HttpHandlers component, Static content handler, Tests and build gate.

## Decisions

Inherits P2, P6 from the root. The redirect handler is example-local (a small class in the example tree), not a component plugin — it exists to prove the seam without bloating `qor_httphandlers`.

## Register handlers on the protocols in main

Edit `examples/advanced/httpserver/main.cpp`: after each `new_ref<HTTPProtocol>` and before the matching `NetworkServer` ctor, call `protocol->AddHandler("/", {"GET"}, new_ref<StaticContentHandler>("/" , webroot))` and `protocol->AddHandler("/redirect", {"GET"}, new_ref<RedirectHandler>(scheme))`. Add `httpredirect.h`/`httpredirect.cpp` to the example: a small `IHTTPHandler` reproducing the old `/redirect` logic (scheme-aware `Location:` from `Host`, 301, `text/plain` body), taking the `HttpScheme` in its ctor (D75) because the filter's scheme is private and the handler contract passes only request+response.

## Add the webroot directory and CMake define

Create `examples/advanced/httpserver/webroot/index.html` (and a `style.css` to exercise MIME) and add `QOR_EXAMPLE_WEBROOT_DIR="${CMAKE_CURRENT_SOURCE_DIR}/webroot"` to the example's `target_compile_definitions` (`CMakeLists.txt:8-12`), mirroring the `QOR_EXAMPLE_TLS_DIR` define.

## Link qor_httphandlers in the example

Edit `examples/advanced/httpserver/CMakeLists.txt`: add `qor_httphandlers` to `portable_libraries` (`:14-17`) so the static handler resolves.

## Smoke-run the server

Run the built `httpserver` and curl `http://localhost:5080/` (expect `webroot/index.html`), `/style.css` (expect `text/css`), `/redirect` (expect 301 + `Location:`), and `/missing` (expect 404); stop condition is all four behaving as expected on both the plain and TLS endpoints.
