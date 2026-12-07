---
Type: Plan
Title: "QORTestCSS test app"
Parent: ../plan.md
Level: 1
Cursor: 6
Items:
  - Title: Write css test CMakeLists and main.cpp
    Status: Atomic
    Content:
  - Title: Fix CopyFilter unit-size memcpy
    Status: Atomic
    Content:
  - Title: Write cssreader.h test helper
    Status: Atomic
    Content:
  - Title: Write parse_tests.cpp
    Status: Atomic
    Content:
  - Title: Wire add_subdirectory and build QORTestCSS
    Status: Atomic
    Content:
  - Title: Run QORTestCSS to exit 0
    Status: Atomic
    Content:
---

## Goal

A `QORTestCSS` test app at `test/components/formats/css` that parses inline `U"..."` CSS fixtures through the full pipeline (`StringSource` -> `UnicodeTextFilter` -> `CopyFilter` -> `CssTokenizerFilter` -> `ParserTokenSink<stylesheet>`) and asserts model shape, gated by build **and run** to exit 0.

## Resume

Cursor 6: all six items are executed. `QORTestCSS.exe` builds and exits 0 with `[TOTAL](7/7)` and `[OK](7/7)`; the D130 `CopyFilter` fix and the `Buffer::UnreadCount` / `InlineProcessor::UnreadCount` sink-buffer fix are in place.

## Context

Parent goal: a new `qor_css` component at `src/components/data/formats/css` that parses CSS stylesheets into an object model and regenerates CSS text from that model, mirroring the parser/generator/model shape of `qor_json`, gated by a `QORTestCSS` test app: parse validation first, then round-trip model-equality validation.

Parent locked decisions (linked, not restated): D112 (target `qor_css`, namespaces `qor::data::{model,parser,generator}::css`), D113 (CSS Syntax L3 normative), D114 (preludes/values as decoded raw text), D115 (`std::u32string` text), D118 (structural `operator==`), D119 (`QORTestCSS` at `test/components/formats/css` mirroring `QORTestHTML`; gate build and run to exit 0; parse-validation fixtures first), D120/D121 (model ownership and `AtRule` two block vectors), D122 (two-stage parser, `ParserTokenSink` over `BufferContext<cssTokenValue>`; chain wiring refined by D128 here), D125 (drop-rule recovery: malformed input yields a model without that rule, not a fatal failure), D126 (model text preserves inter-token whitespace). New here: D128 (chain the two inline filters with the existing `qor_pipeline` `CopyFilter` element), D130 (fix the `CopyFilter` memcpy to the sink buffer's unit size — amends D128, prerequisite of the chain). Inherited: D69, D78 (`cmakebuild` only), D84, D86, D96.

Sibling titles: Module skeleton and build (Refined — `CMakeLists.txt`, `css.cpp`, `purpose.md`, `model/`/`parser/`/`generator/` exist), CSS object model (Refined — `model/{rulemodel,declaration,qualifiedrule,atrule,stylesheet}.h` in `css.h`), CSS parser (Refined — `parser/tokenizerfilter.h` `CssTokenizerFilter`, `parser/tokensink.h` `ParserTokenSink`, `parser/states/_1/stylesheet`, `parser/nodes/` `StylesheetNode`; must be executed before items 2-5 of this plan compile), CSS generator (Refined — `_stylesheet` etc. exist for the Round-trip sibling), Round-trip validation (Planning — adds `roundtrip_tests.cpp` to this app), Deferred CSS categories.

Evidence (read 4 Dec 2026):

- `QORTestHTML` (`test/components/formats/html/`): `main.cpp` is `AppBuilder().Build<Application>("Test HTML")(qor_unlocked).SetRole<app::Role>().Run([]{ return qor::test::Factory::Instance().main(argc, argv); })` plus `ThisModule()`; `CMakeLists.txt` is `set(target QORTestHTML)`, `flags.cmake` include, `add_executable(main.cpp *_tests.cpp)`, `CONSOLE` + `qor_pp_ver_*` defines, framework link set (`qor_module qor_compiler qor_host qor_arch qor_current qor_thread qor_injection qor_sync qor_text qor_issue qor_error qor_log qor_reporting qor_platform qor_application qor_role qor_html qor_sgml qor_signals`), Linux/Windows platform libs, WIN32 POST_BUILD `copy_if_different $<TARGET_RUNTIME_DLLS:...>`. `parse_tests.cpp` uses `qor_pp_test_case` + `qor_pp_assert_that(...).isTrue()` with inline `U"..."` fixtures.
- **The pass-through element the user asked for already exists**: `qor::pipeline::CopyFilter` (`src/framework/data/pipeline/copyfilter.h/.cpp`, already in `qor_pipeline`'s `add_library` source list) — `CopyFilter : Filter` with `ReadFilter`/`WriteFilter` -> `Copy()` -> memcpy `Process()`; it moves units from `ActualSource()->GetBuffer()` to `ActualSink()->GetBuffer()` and propagates EOS. **But its memcpy is wrong for this hop** (found in plan review, 4 Dec 2026): `Copy()` (copyfilter.cpp:30) passes `sourceBuffer->GetUnitSize()` and `Process()` (copyfilter.cpp:45-48) memcpys `sourceUnits * sourceUnitSize`, ignoring `destUnitSize`; the source here is the `UnicodeTextFilter` output, whose `GetUnitSize()` returns the **input** unit size (1 byte — `InlineProcessor<uint32_t, byte>`, inlineprocessor.h:121-124) while `ReadRequest` hands out 4-byte code points, so only 1/4 of the stream would be copied. D130 fixes `CopyFilter` in the framework to memcpy with the **sink** buffer's unit size (pass-through copies equal unit counts, widths may differ). The only existing consumer is `test/framework/test_pipeline.cpp` (built into the `QORTest` target) with byte-unit buffers on both sides — unaffected.
- Element-chain wiring precedent (`test/framework/data/mime/test_mime.cpp` steps 1/16): a `Pipeline` parent carries the flow mode (`SetFlowMode(Push)`, elements `SetParent` to it); the filter element is linked with `SetSource(&source)`/`SetSink(&sink)` and pumped with `filter.Pump(unitsPumped, count)`; `StringSource` (qor_stringsource) takes `std::string` bytes via `SetData`. `UnicodeTextFilter` auto-detects UTF-8 (`UTF8LeadByteHandler`), so `U"..."` fixtures are converted to UTF-8 bytes in the helper.
- Reader-owns-pipeline precedent (`test/components/formats/json/jsonreader.h`, `test/components/protocols/yaml/yamlreader.h`): the reader owns filter + sink members, `Reset`s them per call, pumps, then `Parser().FinalParse()` and `PopNode().AsRef<NodeAdapter<Model>>()->GetObject()`.
- `ParserTokenSink<stylesheet>` ctor takes the tokenizer filter's output `pipeline::Buffer` and sets the `CssTokenContext` (CssParser plan, "Write ParserTokenSink"); `BaseParserSink::Push` -> `Parse()` drives the grammar on each pumped chunk.
- Model members are public (`CssObjectModel` plan): `Stylesheet::m_rules`, `QualifiedRule::m_selector`/`m_declarations`, `AtRule::m_name`/`m_prelude`/`m_rules`/`m_declarations`, `Declaration::m_name`/`m_value`/`m_important`, `Rule::GetType()`.

## Decisions

Locked by this plan 4 Dec 2026 (user-confirmed 4 Dec 2026: "a non-mutating, passthrough, pipeline Filter element between the UnicodeTextFilter and the CssTokenizerFilter, simple and reusable as a non inline copy filter"), recorded in `docs/agent/DECISIONS.md`, not restated here:

- D128: the `UnicodeTextFilter` -> `CssTokenizerFilter` hop is bridged by the existing `qor_pipeline` `CopyFilter` pass-through element in the element chain (`StringSource` -> `UnicodeTextFilter` -> `CopyFilter` -> `CssTokenizerFilter` -> `ParserTokenSink`); no new framework component. Refines D122. Amended by D130: the framework `CopyFilter` memcpy must use the sink buffer's unit size — the fix item below is a prerequisite of this chain.

Settled here, not D-entries:

- Test helper `cssreader.h` with `class CSSReader` owning `UnicodeTextFilter m_textFilter`, `CssTokenizerFilter m_tokenFilter`, `CopyFilter m_copy`, `ParserTokenSink<qor::data::parser::css::stylesheet> m_sink`; per-call `operator()(const std::u32string&)` converts the fixture to UTF-8 with a file-local converter, wires the mime step-1 element chain (Pipeline parent, Push mode, `m_copy.SetSource(&source)`/`m_copy.SetSink(&m_sink)`, source buffer = `m_textFilter`, sink buffer = `m_tokenFilter` via the sink ctor), pumps `m_copy.Pump(...)`, then `FinalParse()` + `PopNode()` -> `StylesheetNode` -> model.
- CMakeLists links the html framework set (minus `qor_html qor_sgml`) plus `qor_css qor_pipeline qor_unicodetextfilter qor_stringsource qor_parsersink qor_parser qor_workflow qor_generator qor_generatorsource qor_stringsink` — the generator-side libs are included now so the Round-trip sibling adds only test sources.
- Fixtures stay `U"..."` literals in `parse_tests.cpp`; assertions are model-shape only (rule counts, names, texts, flags), never generated text (that is the Round-trip sibling).
- Executed 4 Dec 2026: `Buffer::UnreadCount()` was made virtual and `InlineProcessor::UnreadCount()` delegates to `m_sinkBuffer`, because `ParserTokenSink` lookahead must see the delegated sink buffer state rather than the stale base `Buffer` indices.
- Executed 4 Dec 2026: `preludeRun` uses non-consuming `GetItems()` lookahead before committing selector tokens, and the at-rule block grammar uses a rules-first mixed loop so declarations and nested rules can appear in either order.

## Write css test CMakeLists and main.cpp

Create `test/components/formats/css/CMakeLists.txt` mirroring `test/components/formats/html/CMakeLists.txt`: `set(target QORTestCSS)`, `flags.cmake` include, `add_executable(${target} main.cpp parse_tests.cpp)`, `CONSOLE` + `qor_pp_ver_*` defines, the html framework link set with `qor_html qor_sgml` replaced by `qor_css qor_pipeline qor_unicodetextfilter qor_stringsource qor_parsersink qor_parser qor_workflow qor_generator qor_generatorsource qor_stringsink`, the Linux/Windows platform-lib blocks, and the WIN32 POST_BUILD `copy_if_different` DLL block. Create `test/components/formats/css/main.cpp` mirroring html's: license header, `configuration.h`/`tdd/test/test.h`/`module.h`/`currentthread.h`/`platform.h`/`sdk/app.h` includes, `qor_pp_module_requires(ICurrentThread)`, `AppBuilder().Build<Application>("Test CSS")(qor_unlocked).SetRole<app::Role>().Run(... qor::test::Factory::Instance().main(argc, argv) ...)`, `ThisModule()` named "Querysoft Open Runtime: Test CSS Module". Stop condition: both files exist and `Select-String -Pattern "set\(target QORTestCSS\)"` over the CMakeLists prints the line.

## Fix CopyFilter unit-size memcpy

Prerequisite of the D128 chain (D130). Edit `src/framework/data/pipeline/copyfilter.cpp`: `Copy()` (line 30) passes `sinkBuffer->GetUnitSize()` instead of `sourceBuffer->GetUnitSize()` to `Process`, and `Process` (lines 45-48) memcpys `sourceUnits * destUnitSize` (rename the unused `destUnitSize` parameter into use, drop `sourceUnitSize` from the signature in `copyfilter.h`). Pass-through semantics: unit counts are equal on both sides, only widths may differ. Rebuild `qor_pipeline` and run the existing pipeline tests (`test/framework/test_pipeline.cpp` is built into the `QORTest` target; byte-unit buffers on both sides, unaffected). Stop condition: `cmake --build cmakebuild --target qor_pipeline` succeeds and `cmake --build cmakebuild --target QORTest` then `QORTest.exe` exits 0 with the pipeline cases passing.

## Write cssreader.h test helper

Create `test/components/formats/css/cssreader.h` (license header + `// doc: docs/src/test/components/formats/css/cssreader.md`, yamlreader.h precedent): a file-local `static std::string ToUtf8(const std::u32string&)` converter (UTF-8 encode, 1-4 byte sequences); `class CSSReader` owning `qor::text::components::UnicodeTextFilter m_textFilter`, `qor::data::parser::css::CssTokenizerFilter m_tokenFilter`, `qor::pipeline::CopyFilter m_copy`, `qor::pipeline::components::ParserTokenSink<qor::data::parser::css::stylesheet> m_sink` (ctor takes `m_tokenFilter`, per the CssParser plan). `qor::ref_of<qor::data::model::css::Stylesheet>::type operator()(const std::u32string& css)`: `m_textFilter.Reset(128,128)`, `m_tokenFilter.Reset(128,128)`, `m_sink.Reset()`; local `qor::pipeline::Pipeline parent; parent.SetFlowMode(qor::pipeline::Element::Push);` (mime step-1 shape); local `StringSource source; source.SetParent(&parent); source.SetBuffer(m_textFilter); source.SetData(ToUtf8(css));`; `m_copy.SetParent(&parent); m_copy.SetSource(&source); m_copy.SetSink(&m_sink);` (`m_sink` already buffers `m_tokenFilter`); `size_t pumped = 0; m_copy.Pump(pumped, utf8.size());` (the count is an upper bound in the copy filter's input units — code points — while `utf8.size()` is a byte count; over-pumping is harmless because EOS propagation ends the flow, mime step-16 precedent); `m_sink.Parser().FinalParse();`; return `m_sink.Parser().PopNode().AsRef<qor::data::parser::css::StylesheetNode>()->GetObject()`. Stop condition: the file exists and `Select-String -Pattern "class CSSReader"` prints the class line.

## Write parse_tests.cpp

Create `test/components/formats/css/parse_tests.cpp` (license header, `configuration.h`, `tdd/tdd.h`, `css.h`, `parser/cssparser.h` if the parser aggregate exists else the named parser headers, `cssreader.h`): `qor_pp_test_case` fixtures, each parsing an inline `U"..."` fixture through `CSSReader` and asserting model shape on the returned `Stylesheet` — (1) one qualified rule: `m_rules.size() == 1`, `GetType() == qualified`, selector text, one declaration name/value, `m_important == false`; (2) several rules and declarations: counts and names; (3) at-rule with block: `@media` name and prelude text, nested qualified rule in `m_rules` and declaration in `m_declarations` (D121 vectors); (4) `color: red !important` sets `m_important`; (5) comments discarded (D116): fixture with `/* ... */` yields the same model shape as without and no comment characters in model text; (6) whitespace preserved (D126): selector/value text keeps inter-token whitespace; (7) drop-rule (D125): a malformed rule between two well-formed ones (e.g. `@ ;` between two qualified rules) yields a model with only the two good rules, no fatal failure. Stop condition: the file exists and `Select-String -Pattern "qor_pp_test_case"` over it prints at least 7 lines.

## Wire add_subdirectory and build QORTestCSS

Add `add_subdirectory(css)` to `test/components/formats/CMakeLists.txt` (after `html`) and build in `cmakebuild` (D78): configure if needed, then `cmake --build cmakebuild --target QORTestCSS`. Stop condition: the build prints `QORTestCSS` (or `QORTestCSS.exe`) with no errors.

## Run QORTestCSS to exit 0

Run the built `QORTestCSS.exe` from `cmakebuild` (the POST_BUILD DLL copy puts its runtime DLLs beside it) and check the exit code (D119 gate). Stop condition: the process exits 0 with the parse-validation cases passing.
