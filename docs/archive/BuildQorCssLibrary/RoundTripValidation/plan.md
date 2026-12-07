---
Type: Plan
Title: "Round-trip validation"
Parent: ../plan.md
Level: 1
Cursor: 5
Items:
  - Title: Write csswriter.h test helper
    Status: Atomic
    Content:
  - Title: Write roundtrip_tests.cpp
    Status: Atomic
    Content:
  - Title: Add roundtrip_tests.cpp to the QORTestCSS build
    Status: Atomic
    Content:
  - Title: Build QORTestCSS with the round-trip tests
    Status: Atomic
    Content:
  - Title: Run QORTestCSS to exit 0
    Status: Atomic
    Content:
---

## Goal

The final gate: `roundtrip_tests.cpp` fixtures that parse (or build) a model, generate CSS text through the generator states, re-parse the text, and assert `model == reparsed_model` (D118), gated by `QORTestCSS.exe` exit 0.

## Resume

Cursor 5: all five items are executed. `QORTestCSS.exe` exits 0 with `[TOTAL](18/18)` and `[OK](18/18)` — 7 parse-validation fixtures plus 11 round-trip fixtures.

## Context

Parent goal: a new `qor_css` component at `src/components/data/formats/css` that parses CSS stylesheets into an object model and regenerates CSS text from that model, mirroring the parser/generator/model shape of `qor_json`, gated by a `QORTestCSS` test app: parse validation first, then round-trip model-equality validation.

Parent locked decisions (linked, not restated): D112 (target `qor_css`, namespaces `qor::data::{model,parser,generator}::css`), D113 (CSS Syntax L3 normative), D114 (preludes/values as decoded raw text — string quotes are not in the model), D115 (`std::u32string` model text, ASCII-only generator output), D117/D127 (generator states, context-aware passthrough escaping, §5.4 hex escapes with trailing space), D118 (round-trip gate `model == reparsed_model`, structural `operator==`), D119 (`QORTestCSS` at `test/components/formats/css`, gate build and run to exit 0), D120/D121 (model ownership, `AtRule` two block vectors), D126 (model text preserves inter-token whitespace; generator emits it verbatim), D128 (reader chain `StringSource` -> `UnicodeTextFilter` -> `CopyFilter` -> `CssTokenizerFilter` -> `ParserTokenSink`). New here: D129 (writer chain `GeneratorSource<_stylesheet>` -> `StringSink`). Inherited: D69, D78 (`cmakebuild` only), D84, D86, D96.

Sibling titles: Module skeleton and build (Refined), CSS object model (Refined — `operator==` surface: `Stylesheet::operator==` compares `m_rules` element-wise through the free `operator==(const Rule&, const Rule&)`), CSS parser (Refined — `CSSReader` input side), CSS generator (Refined — `_stylesheet`/`_qualifiedrule`/`_atrule`/`_declaration`/`_text` states exist; the library ships states only and its plan assigns buffer sizing and driving to this sibling), QORTestCSS test app (Refined — `main.cpp`, `cssreader.h`, `parse_tests.cpp` exist; its CMakeLists already links `qor_generatorsource qor_stringsink` "so the Round-trip sibling adds only test sources").

Evidence (read 4 Dec 2026):

- `GeneratorSource` (`src/components/data/pipeline/sources/generatorsource/generatorsource.h`, target `qor_stringsink`'s sibling `qor_generatorsource`): the pipeline ctor `GeneratorSource(const pipeline::Buffer& buffer, TArgs&&... args)` builds `new_ref<TObjectState>(&m_generator, args...)`, `SetBuffer(buffer)`, and owns the output `Context`; `ReadBytes` returns 0 once `m_generator.IsComplete()`, which ends the pipeline; generation that runs out of buffer space mid state resumes on the next pull. `_stylesheet(Generator*, Stylesheet*)` matches the variadic args (CssGenerator plan).
- `StringSink` (`src/components/data/pipeline/sinks/stringsink/stringsink.h`, target `qor_stringsink`): `Sink` whose `WriteBytes` appends to `m_data`; `std::string GetData()` returns the accumulated text.
- Writer precedent (`test/components/formats/json/jsonwriter.h`, `test/components/protocols/yaml/yamlwriter.h`): `GeneratorSource<XState>(m_buffer, model)` + `Pipeline(source, sinkConnector, Push).Connect().PumpAll(size)` over one shared `PODBuffer<byte>` — but their sink is a `FileConnector` (a `Plug`). `Pipeline` has no `(Source&, Sink&)` ctor (`pipeline.h:30-37`), so with a `StringSink` the elements are wired by hand in the mime-test shape: `Pipeline parent; parent.SetFlowMode(Push);` + `SetParent(&parent)` on each element + `sink.SetBuffer(&m_buffer)` (same buffer both ends) + `source.SetSink(&sink); sink.SetSource(&source);` + `parent.SetSource(&source); parent.SetSink(&sink);` + `parent.PumpAll(units)` (mime `test_mime.cpp` steps 1/16 wiring, jsonwriter shared-buffer rule; `Pipeline::PumpAll` dereferences the Pipeline's own `m_source`/`m_sink` — pipeline.cpp:223 — so the parent needs them set, not just the elements).
- Direct-buffer generator driving (`test/components/formats/json/generator/test_jsongenerator.cpp`) exists but was rejected for this sibling: the user confirmed the pipeline shape (D129), and it matches the link set the QORTestCSS plan already chose.
- Generated text is ASCII-only (D115/D127), so widening `GetData()` bytes to `std::u32string` (each byte -> one code point) feeds `CSSReader::operator()(const std::u32string&)` unchanged.
- Model equality surface (CssObjectModel plan): `Stylesheet` has a member `operator==`; models are move-only (`std::unique_ptr<Rule>` members), so fixtures hold `ref_of<Stylesheet>::type` from `CSSReader` and compare `*m1 == *m2`.
- Known lossy-but-model-equal case (CssGenerator plan, D114): `@charset "utf-8"` regenerates as `@charset utf-8`; round-trip fixtures assert model equality, never text identity.

## Decisions

Locked by this plan 4 Dec 2026 (user-confirmed 4 Dec 2026: pipeline `GeneratorSource<_stylesheet>` -> `StringSink` over one shared buffer, not the direct Generator+fixed-buffer json shape), recorded in `docs/agent/DECISIONS.md`, not restated here:

- D129: the qor_css test writer drives the generator through a Push pipeline — `GeneratorSource<generator::css::_stylesheet>` -> `StringSink` over one shared `PODBuffer<byte>`, elements wired by hand (no `Pipeline(Source&, Sink&)` ctor) — and the ASCII result is widened to `std::u32string` for re-parsing; refines D119.

Settled here, not D-entries:

- Test helper `csswriter.h` with `class CSSWriter`: member `qor::pipeline::PODBuffer<byte> m_buffer` (ctor default 1024, jsonwriter `JSONWriter` precedent — `PumpAll` multi-pull makes sizing non-critical), `std::u32string operator()(qor::data::model::css::Stylesheet* model)` doing the hand-wired chain above and widening `sink.GetData()` byte-by-byte.
- Round-trip property per fixture: single round-trip model equality only — `*CSSReader()(css) == *CSSReader()(CSSWriter()(CSSReader()(css).get()))` via a file-local `static bool RoundTrip(const std::u32string&)` helper; no text-identity or double-round-trip assertions (D118).
- Fixture set (parent coverage list, one `qor_pp_test_case` each): (1) qualified rule + `!important`; (2) at-rule with block holding both a declaration and a nested qualified rule (D121 vectors, generator emits declarations then nested rules); (3) at-rule without block (`@import url(x);` — emitted `;`-terminated); (4) comment discard (D116) — fixture with `/* ... */` round-trips to the same model; (5) preserved whitespace (D126) — `h1 , h2 { color : red ; }`; (6) non-ASCII in name and value (`café: naïve;` — hex escapes re-decode to the same text); (7) hex escape in source (`a\41 b` -> model text `aAb` -> verbatim ident -> `aAb`); (8) §9 adjacency: non-ASCII immediately followed by an ASCII ident char with no space in model text (`éx` -> `\e9 x` -> `éx`, the hex-escape trailing space consumed as the delimiter, D126/D127); (9) ident-mode leading digit (`\31 23` -> model name `123` -> `\31 23` -> `123`); (10) lossy-but-equal `@charset "utf-8"` (D114, CssGenerator plan); (11) constructed-model fixture — build a `Stylesheet` in code (qualified rule + at-rule with nested rule and declaration) without the parser, generate, re-parse, compare equal — the parent's "build or parse a model" branch.

## Write csswriter.h test helper

Create `test/components/formats/css/csswriter.h` (license header + `// doc: docs/src/test/components/formats/css/csswriter.md`, cssreader.h precedent): includes `src/framework/data/pipeline/pipeline.h`, `src/framework/data/pipeline/podbuffer.h`, `src/components/data/pipeline/sources/generatorsource/generatorsource.h`, `src/components/data/pipeline/sinks/stringsink/stringsink.h`, `src/components/data/formats/css/cssgenerator.h`, `src/components/data/formats/css/model/stylesheet.h`; `class CSSWriter` with `explicit CSSWriter(size_t bufferSize = 1024) : m_buffer(bufferSize){ }` and `std::u32string operator()(qor::data::model::css::Stylesheet* model)`: `qor::pipeline::components::GeneratorSource<qor::data::generator::css::_stylesheet> source(m_buffer, model);` (pipeline ctor already `SetBuffer`s), `qor::pipeline::components::StringSink sink;`, `qor::pipeline::Pipeline parent; parent.SetFlowMode(qor::pipeline::Element::FlowMode::Push);`, `source.SetParent(&parent); sink.SetParent(&parent); sink.SetBuffer(&m_buffer); source.SetSink(&sink); sink.SetSource(&source); parent.SetSource(&source); parent.SetSink(&sink);` (`PumpAll` uses the parent's own `m_source`/`m_sink`), `size_t pumped = 0; parent.PumpAll(pumped);`, then widen `sink.GetData()` into a `std::u32string` (one code point per byte) and return it; member `qor::pipeline::PODBuffer<byte> m_buffer;`. Stop condition: the file exists and `Select-String -Pattern "class CSSWriter"` prints the class line.

## Write roundtrip_tests.cpp

Create `test/components/formats/css/roundtrip_tests.cpp` (license header, `configuration.h`, `tdd/tdd.h`, `css.h`, `cssreader.h`, `csswriter.h`): file-local `static bool RoundTrip(const std::u32string& css)` — `CSSReader reader; auto m1 = reader(css); std::u32string text = CSSWriter()(m1.get()); auto m2 = reader(text); return *m1 == *m2;` — and the 11 `qor_pp_test_case` fixtures of the Decisions list, each `qor_pp_assert_that(RoundTrip(U"...")).isTrue()` except fixture (11), which builds the model in code (a `Stylesheet` with a `QualifiedRule` (`m_selector U"a"`, one `Declaration`) and an `AtRule` (`m_name U"media"`, prelude `U" screen"`, one nested `QualifiedRule`, one `Declaration`)), generates with `CSSWriter`, re-parses with `CSSReader`, and asserts `*generated_reparsed == *built` (built model held in a local `Stylesheet`, passed by pointer). Stop condition: the file exists and `Select-String -Pattern "qor_pp_test_case"` over it prints at least 11 lines.

## Add roundtrip_tests.cpp to the QORTestCSS build

Edit `test/components/formats/css/CMakeLists.txt`: add `roundtrip_tests.cpp` to the `add_executable(${target} ...)` source list (after `parse_tests.cpp`); the generator-side link libs (`qor_generator qor_generatorsource qor_stringsink`) are already present (QORTestCSS plan). Stop condition: `Select-String -Pattern "roundtrip_tests.cpp"` over the CMakeLists prints the `add_executable` line.

## Build QORTestCSS with the round-trip tests

Build in `cmakebuild` (D78): `cmake --build cmakebuild --target QORTestCSS`. Stop condition: the build prints `QORTestCSS` (or `QORTestCSS.exe`) with no errors.

## Run QORTestCSS to exit 0

Run the built `QORTestCSS.exe` from `cmakebuild` (runtime DLLs are beside it from the POST_BUILD copy) and check the exit code (D119 gate, parent: "Gate: `QORTestCSS.exe` exit 0 with the round-trip fixtures included"). Stop condition: the process exits 0 with the parse-validation and round-trip cases passing.

## Execution notes

Executed 4 Dec 2026:

- `csswriter.h` uses `qor::pipeline::PODBuffer<qor::byte>` and includes `src/configuration/configuration.h` because `byte` is `qor::byte`.
- `qor::Ref` has no `.get()`; the call site uses `first.operator->()`.
- At-rule generation now emits `@` separately and strips the model name's leading `@` before pushing the name text, matching the parser/model convention that `AtRule::m_name` includes `@`.
- At-rule generation inserts a space before a non-empty prelude, matching the parser's trimmed prelude text.
- `_text` ident mode hex-escapes a leading digit and a leading `-` followed by a digit, preventing generated identifiers such as `123` from reparsing as numbers.
- `QORTestCSS.exe` passes 18/18 fixtures; main `QORTest.exe` also passes 695/695 after the generator fixes.
