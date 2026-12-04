---
Type: Plan
Title: "QORTestHTML test app"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Test app skeleton
    Status: Atomic
    Content:
  - Title: Parse and round-trip tests
    Status: Atomic
    Content:
  - Title: Tree surgery tests
    Status: Atomic
    Content:
  - Title: Attribute and element tests
    Status: Atomic
    Content:
  - Title: Signal tests
    Status: Atomic
    Content:
  - Title: Build and run gate
    Status: Atomic
    Content:
---

## Goal

`QORTestHTML` at `test/components/formats/html/` - the first consumer of `qor_html` - exercising parse/round-trip, tree surgery, attributes and the element factory, and signal firing, and running green as the module's end-to-end gate.

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: a new `qor_html` component at `src/components/data/formats/html` providing the HTML5 DOM API over the qor_sgml document model; this plan is the QORTestHTML root item, after ModuleSkeletonAndBuild, Core node model, Parse entry point, HTML element family, and Event signals (all Refined).
- Locked decisions: D94 (location, namespace `qor::data::html`, D86 pattern), D95 (DOM owns tree structure; data in sgml structs), D96 (DOMString is `std::u32string`), D97 (WebIDL attributes as member functions), D98 (core APIs real, behavior empty), D99/D109-D111 (named zero-arg `qor_signals` members on EventTarget; `SlotBase::sender()` identifies the target; `click`/`focus`/`blur` are fire points), D100 (first-pass scope; collections/CSS/selectors/Event hierarchy absent - nothing to test for them), D101 (Doctype node kind), D102 (DOM misuse throws `qor::Serious`), D103 (parse failure throws `qor::Serious` carrying the sgml Diagnostic), D104 (raw-text elements parse/emit raw under `HTML_PROFILE`), D105-D108 (element family enumeration, shared headers, reflection helpers, internal text helper). Inherited: D69, D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86.
- Sibling state (all Refined, none executed yet - this plan runs against the module as the sibling plans deliver it): ModuleSkeletonAndBuild (`qor_html` SHARED dll, links `qor_module qor_error qor_sgml qor_signals`); CoreNodeModel (`html/model/{node,element,attr,document,...}`, identity cache, `childNodes()` -> `std::vector<Node*>` snapshot, cross-document misuse throws); ParseEntryPoint (`Document::parse`/`serialize`/`DOMParser`, umbrella `html.h` includes the `model/` headers + `domparser.h`); HtmlElementFamily (~66 classes, `elements/elementfactory.h` consulted by the identity cache and `createElement`, `reflect.h` internal, factory include kept out of public headers); EventSignalsOnEventTarget (`EventTarget : qor::SignalBase` in `html/events/eventtarget.h`, signal members per D110).

Evidence of the test-app shape (read 4 Dec 2026):

- `test/components/formats/CMakeLists.txt` is two lines: `add_subdirectory(json)`, `add_subdirectory(sgml)`.
- `test/components/formats/sgml/CMakeLists.txt` (32 lines) is the template: `set(target QORTestSGML)`, `include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")`, `add_executable(${target} main.cpp <per-category test .cpps>)`, `target_compile_definitions(${target} PRIVATE CONSOLE qor_pp_ver_major/minor/patch=...)`, a `qor_libraries` list (`qor_module qor_compiler qor_host qor_arch qor_current qor_thread qor_injection qor_sync qor_text qor_issue qor_error qor_log qor_reporting qor_platform qor_application qor_role`), Linux/Windows platform-lib branches (`linqor_*` / `winqor_*`), and the WIN32 POST_BUILD `copy_if_different $<TARGET_RUNTIME_DLLS:...>` into the exe dir.
- `test/components/formats/sgml/main.cpp` is the app template: license header, includes `src/configuration/configuration.h`, `src/qor/tdd/test/test.h`, `src/qor/module/module.h`, `src/qor/essentials/current/currentthread.h`, `src/platform/platform.h`, `sdk/app.h`; `qor_pp_module_requires(ICurrentThread)`; `main` = `AppBuilder().Build<Application>("Test SGML")(qor_unlocked).SetRole<app::Role>().Run([...]{ return qor::test::Factory::Instance().main(argc, argv); })`; local `ThisModule`.
- Test framework: `qor_pp_test_case(name) { }` auto-registers (`src/qor/tdd/test/autoreg.h`); assertions `qor_pp_assert_that(expr).isTrue()/.isFalse()`; the proposition set in `src/qor/tdd/assert/proposition/` adds `isEqualTo`, `hasSize`, `isEmpty`, `hasValue`, `isNull`, comparisons - use them for DOM-shape comparisons. `Factory::Instance().main` returns the process exit code.
- Exception-test precedent: `test/uri/test_uri.cpp:77-95` - `try { ... } catch (const E&) { thrown = true; } qor_pp_assert_that(thrown).isTrue();`. `qor::Serious` is catchable with `qor_error` linked (already in `qor_libraries`).
- `qor_sgml` is a SHARED dll whose only source is the stamp TU (`sgml/CMakeLists.txt:3`); the engine itself is header-only, which is why QORTestSGML includes sgml headers without linking `qor_sgml`. `qor_html` is different: its classes are exported with out-of-line bodies, so QORTestHTML must link `qor_html` (import lib) and `qor_signals` (`qor::connect`/`disconnect`, `SlotBase` are `QOR_SIGNALS`-exported); link `qor_sgml` too for the `EmitOptions`/`Diagnostic` types the fixtures touch.
- No `add_test`/`enable_testing` anywhere under `test/` - test apps are standalone executables run by hand from their build dir.
- The element class headers (`html/elements/*.h`) are not in the `html.h` umbrella (ParseEntryPoint locked umbrella = `model/` + `domparser.h`), and the factory header is internal - element/signal fixtures include the element headers directly and check class mapping with `dynamic_cast`.

## Decisions

Choices this plan locks (round-trip policy and gate user-confirmed 4 Dec 2026):

- **Round-trip policy** (user, 4 Dec 2026): never assert on the emitted markup string. Every round-trip fixture calls `serialize()`, re-parses the result with `Document::parse` into a fresh `Document`, and compares DOM shape - GI, attribute name/value sets, text-node content, child structure - against expectations. Byte-level emitter fidelity is not this suite's concern (the sgml suite covers the emitter directly).
- **Gate** (user, 4 Dec 2026): build **and run**: configure, `cmake --build cmakebuild --target QORTestHTML --config Debug`, then run `cmakebuild/test/components/formats/html/Debug/QORTestHTML.exe`; stop condition exit 0 with all cases passing. This is where the deferred round-trip gate finally runs.
- **App shape** (plan-local): `test/components/formats/html/CMakeLists.txt` is the sgml file with `set(target QORTestHTML)`, sources `main.cpp parse_tests.cpp node_tests.cpp element_tests.cpp signal_tests.cpp`, and `qor_html qor_sgml qor_signals` appended to the link list; `main.cpp` is the sgml main with `"Test HTML"` and `ThisModule` string `"Querysoft Open Runtime: Test HTML Module"`; `add_subdirectory(html)` after `add_subdirectory(sgml)` in `test/components/formats/CMakeLists.txt`.
- **File split mirrors the categories** (sgml precedent): `parse_tests.cpp`, `node_tests.cpp`, `element_tests.cpp`, `signal_tests.cpp`; each includes `src/configuration/configuration.h`, `src/qor/tdd/tdd.h`, and `src/components/data/formats/html/html.h` (plus element headers where needed).
- **Skeleton stubs the test files** (user, 4 Dec 2026): the skeleton item also creates the four test `.cpp`s as license-header-only stubs, so the fixed source list configures and builds from item 1; each test item fills its own file.
- **Per-item stop condition** (user, 4 Dec 2026): each test-file item closes with `cmake --build cmakebuild --target QORTestHTML --config Debug` + running the exe green with that file's fixtures; the gate item re-runs the full suite.
- **Fixtures are inline `U"..."` literals** (sgml precedent) - no fixture files on disk, no filesystem dependency.
- **Exception fixtures** use the try/catch + flag + assert pattern (test_uri precedent); the malformed-markup fixture uses a stray end tag (`</nope>` with no matching open element - the builder's `CloseElement` fails even with OmitTag inference on, `structure/builder.h:236`).
- Test files carry the license header only (the `// doc:` mirror rule applies to `src/` files).

## Test app skeleton

Create `test/components/formats/html/CMakeLists.txt` and `main.cpp` per Decisions, plus license-header-only stubs for `parse_tests.cpp node_tests.cpp element_tests.cpp signal_tests.cpp`; edit `test/components/formats/CMakeLists.txt` to add `add_subdirectory(html)` after `add_subdirectory(sgml)`. Stop condition: configure succeeds and `cmake --build cmakebuild --target QORTestHTML --config Debug` exits 0 with the stub sources; the exe links `qor_html` but uses none of it yet.

## Parse and round-trip tests

`parse_tests.cpp`: parse a small inline HTML5 document (`<!DOCTYPE html>`, head/title, body with nested `div`/`p`/`img` carrying attributes, an inline `<script>` body containing `<` and `&`) and assert `documentElement()->nodeName()`, `doctype()->name()`, and the child structure via `childNodes()`; `DOMParser::parseFromString(src, U"text/html")` succeeds; a wrong mimeType throws `qor::Serious`; malformed markup - a stray `</nope>` end tag with no matching open element - throws `qor::Serious`; round-trip per Decisions - `serialize()` (default `EmitOptions`) -> re-parse -> compare DOM shape, including the raw-text script body and the doctype surviving intact. Stop condition: build + run green with these fixtures.

## Tree surgery tests

`node_tests.cpp`: `createElement`/`createTextNode`/`createComment`/`createDocumentFragment`; `appendChild`, `insertBefore(child, nullptr)`, `removeChild`, `replaceChild` on the body; wrapper identity (two navigations to the same node return the same `Node*`); `parentNode`/`parentElement`/`previousSibling`/`nextSibling` after mutation; `childNodes()` snapshot reflects each mutation; `cloneNode(false)` vs `cloneNode(true)` independence; fragment children splice on insertion; a removed subtree stays alive detached and re-attaches; `appendChild` of a node owned by a different `Document` throws `qor::Serious` (D102). Stop condition: build + run green with these fixtures.

## Attribute and element tests

`element_tests.cpp`: `setAttribute`/`getAttribute`/`removeAttribute`/`hasAttribute` case-insensitive ASCII (get `CLASS` finds stored `class`; set updates in place preserving stored name case); `getAttribute` nullopt when absent; `attributes()` snapshot and `Attr::name()`/`value()`/`ownerElement()`; factory mapping via `dynamic_cast` on `createElement` results - `U"DIV"` -> `HTMLDivElement`, `U"section"` -> `HTMLElement`, `U"my-tag"` -> `HTMLUnknownElement`, and a parsed mixed-case `<DiV>` wraps as `HTMLDivElement`; reflection spot checks - `className`<->`class`, `htmlFor`<->`for`, bool presence semantics (`hidden`), int spec default (`rowSpan`), enum getter semantics on `HTMLInputElement::type` (a mixed-case stored value still matches the enum - `reflectEnum` lowercases the stored value for matching; the setter does not rewrite storage). Include the needed `html/elements/` headers directly (umbrella covers `model/` + `domparser.h` only). Stop condition: build + run green with these fixtures.

## Signal tests

`signal_tests.cpp`: a `qor::SlotBase` receiver connected with `qor::connect(el, &HTMLElement::click, &recv, &Recv::onClick)`; `el->click()` fires and `SlotBase::sender()` equals the firing element (D109); a lambda slot variant; `qor::disconnect` stops delivery; `input`/`change` fire on `HTMLInputElement`/`HTMLSelectElement`/`HTMLTextAreaElement`/`HTMLOptionElement`/`HTMLButtonElement` by calling the named member; `load` fires on `HTMLImageElement`/`HTMLMediaElement` (no tag of its own - create `U"video"` or `U"audio"`)/`HTMLIFrameElement`/`HTMLObjectElement`/`HTMLEmbedElement`/`HTMLLinkElement`/`HTMLStyleElement`/`HTMLScriptElement`; `focus()`/`blur()` are fire points (D111). `signal.h` arrives transitively through `eventtarget.h` via `node.h`. Stop condition: build + run green with these fixtures.

## Build and run gate

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target QORTestHTML --config Debug`, then run `cmakebuild/test/components/formats/html/Debug/QORTestHTML.exe`. Stop condition: the build exits 0 and the exe exits 0 with every case passing. The WIN32 POST_BUILD copy places `qor_html.dll`, `qor_sgml.dll`, and `qor_signals.dll` beside the exe.
