---
Type: Plan
Title: "HttpHandlers component"
Parent: "../plan.md"
Level: 1
Cursor: 3
Items:
  - Title: Create the component tree and module file
    Status: Atomic
    Content:
  - Title: Add the subdirectory to the build
    Status: Atomic
    Content:
  - Title: Configure and build the empty target
    Status: Atomic
    Content:
---

## Goal

Stand up `src/components/httphandlers` as a new built SHARED module `qor_httphandlers` that links `qor_http`, so handler plugins have a home that is a separate component from the protocol.

## Context

From the root plan (`../plan.md`): make `examples/advanced/httpserver` extensible by registering path+verb handlers on the `HTTPProtocol` after creation and before use, dispatching them in `HTTPFilter`, with the exemplar static-content plugin in a new `src/components/httphandlers` component.

Locked decisions this node plans under: P1 (plugins live in `qor_httphandlers`, which links `qor_http`; the dependency never runs the other way) and D1 (unit of work = one CMake library).

Pattern to copy: `src/components/protocols/echo/CMakeLists.txt` (SHARED lib, `QOR_ECHO` define, version defines, `qor_module qor_host qor_current qor_sync qor_injection` link set) and `src/components/protocols/http/qor_http.cpp` (the `ThisModule()` module file). `src/components/CMakeLists.txt:1-5` lists the component subdirectories. Siblings: Handler interface and registry, Filter dispatch, Static content handler, Wire the httpserver example, Tests and build gate.

## Decisions

Inherits P1, D1 from the root. Module define is `QOR_HTTPHANDLERS`; link set is the echo core set plus `qor_http` (for `IHTTPHandler`/`HTTPHandlerRegistry`) and `qor_uri` if the static handler needs URI helpers.

## Create the component tree and module file

Create `src/components/httphandlers/qor_httphandlers.cpp` — a `ThisModule()` returning a static `qor::Module("Querysoft Open Runtime: HTTP Handlers Module", ...)` exactly like `qor_http.cpp:11-15` — and `src/components/httphandlers/CMakeLists.txt` with `set(target qor_httphandlers)`, `add_library(${target} SHARED qor_httphandlers.cpp ...)`, the `QOR_HTTPHANDLERS` + version compile definitions, and `target_link_libraries(${target} qor_module qor_host qor_current qor_sync qor_injection qor_http)`. The static handler sources join the `add_library` list in the Static content handler node.

## Add the subdirectory to the build

Edit `src/components/CMakeLists.txt`: add `add_subdirectory(httphandlers)` alongside the existing five.

## Configure and build the empty target

Run the CMake configure and build `qor_httphandlers` alone; stop condition is the target links with zero errors, proving the module skeleton is wired before any handler lands in it.
