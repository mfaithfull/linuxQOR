---
Type: Plan
Title: "Tests and build gate"
Parent: "../plan.md"
Level: 1
Cursor: 3
Items:
  - Title: Full build of the touched targets
    Status: Atomic
    Content:
  - Title: Run the HTTP test suites
    Status: Atomic
    Content:
  - Title: Update wiki and memory-bank
    Status: Atomic
    Content:
---

## Goal

Prove the whole change holds together: every touched target builds, both HTTP test suites are green with dispatch in place, and the durable docs record the new seam.

## Context

From the root plan (`../plan.md`): make `examples/advanced/httpserver` extensible by registering path+verb handlers on the `HTTPProtocol` after creation and before use, dispatching them in `HTTPFilter`, with the exemplar static-content plugin in a new `src/components/httphandlers` component.

This is the acceptance gate for the whole tree. Everything it verifies landed in the earlier siblings: Handler interface and registry, Filter dispatch, HttpHandlers component, Static content handler, Wire the httpserver example.

Code anchors: the suites are `test/components/protocols/http/` (the `QORTestHTTPFilter` target) and the new `test/components/httphandlers/` (`QORTestHTTPHandlers`); the example is `examples/advanced/httpserver`. The wiki module page is `docs/wiki/modules/qor_http.md`; the memory-bank architecture note is `memory-bank/systemPatterns.md`.

## Decisions

Inherits the root decisions; adds none.

## Full build of the touched targets

Configure and build `qor_http`, `qor_httphandlers`, the `httpserver` example, and both test targets; stop condition is a clean build with zero errors across all of them.

## Run the HTTP test suites

Run `QORTestHTTPFilter` (now carrying the registered-handler, 405+Allow, 404 and fallback cases) and `QORTestHTTPHandlers`; stop condition is both suites green, with the pre-existing null-registry filter cases still passing.

## Update wiki and memory-bank

Update `docs/wiki/modules/qor_http.md` to describe the handler interface, the registry, and the changed `GetNewRequestFilter` injection; add the handler-plugin seam to `memory-bank/systemPatterns.md` as a critical implementation path. Per AGENTS.md, the `// doc:` shadow docs for each touched `src/` header are updated in the node that changed the header, not here — this item covers only the wiki and memory-bank.
