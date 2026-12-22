---
Type: WikiPage
PageType: module
Title: "qor_unicodetextfilter"
Target: qor_unicodetextfilter
Status: current
LastVerified: 2026-12-22
Claims: 16
Summary: "The group's only type-changing filter and the region's only filter with configured consumers: a 641-line BOM-sniffing byte-to-UTF-32 state machine of 27 handlers that defaults to UTF-8 NoBOM, whose judge compiles clean since the C4701 codePoint fix."
Anchors:
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter, symbol: qor_unicodetextfilter, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/CMakeLists.txt, symbol: qor_unicodetextfilter, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/CMakeLists.txt, anchor: commit:e9e4cd1e475e95d18f7e7a771ea6aee3bb972e71, verified: 2026-11-25 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/CMakeLists.txt, anchor: commit:e22bfa2c1df676c76c0497874594c60af05b3270, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/CMakeLists.txt, anchor: commit:bed4ade0ad6f3d6ef64ee75d1bc6578f8a04c1e4, verified: 2026-12-21 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/textfilter.h, symbol: UnicodeTextFilter, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/textfilter.cpp, symbol: UnicodeTextFilter::FirstByteHandler, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/textfilter.cpp, symbol: UnicodeTextFilter::UTF8LeadByteHandler, verified: 2026-12-06 }
  - { kind: in-tree, path: test/components/formats/json/CMakeLists.txt, symbol: qor_unicodetextfilter, verified: 2026-11-18 }
  - { kind: in-tree, path: test/components/protocols/yaml/CMakeLists.txt, symbol: qor_unicodetextfilter, verified: 2026-11-18 }
Sources:
  - hook-e9e4cd1e47-qor_unicodetextfilter
  - hook-e22bfa2c1d-qor_unicodetextfilter
  - hook-bed4ade0ad-qor_unicodetextfilter
Judges:
  - cmake --build cmakebuild --target qor_unicodetextfilter --parallel 8
---

# qor_unicodetextfilter

Configured at `src/components/data/pipeline/filters/CMakeLists.txt:5`; the folder is 4 files,
755 lines: 14-line `CMakeLists.txt`, 86-line `textfilter.h`, 641-line `textfilter.cpp`, and
`qor_unicodetextfilter.cpp` at 14 lines - a real `ThisModule()` bootstrap here, unlike the
linereader sibling's 0-byte one. It is the heaviest of the five filter folders by a wide margin,
and `FEATURES.md` carries no row for it: the table names the base64 filters (`:49`, `:50`),
jpeg (`:101`) and pipeline itself (`:68`), but never this target.

- `UnicodeTextFilter : public pipeline::InlineProcessor<uint32_t, byte>` (`textfilter.h:21`)
  takes bytes in and emits UTF-32 code points out - the only filter in this family that changes
  type; the ctor seeds 128/128 buffers plus `m_nextHandler = FirstByteHandler`
  (`textfilter.cpp:13-15`).
- The decoder is a byte state machine: 27 private `bool Handler()` members (`textfilter.h:39-65`)
  driven through a member function pointer `m_nextHandler` (`:67`); `FirstByteHandler`
  (`textfilter.cpp:114`) fans out on BOM prefix to UTF-32BE (`:126`), UTF-8 (`:131`), UTF-16BE
  (`:136`), the LE pair (`:141`), and the no-BOM default is UTF-8, not ASCII (`:147-148`);
  `ErrorHandler` (`:426`) re-enters the stream at `ASCIIHandler` (`:437`) or
  `UTF8LeadByteHandler` (`:440`).
- The UTF-8 lead-byte length comes from `qor_text`'s shared table: the filter includes
  `src/qor/essentials/text/codec/codepages/utf8table.h` (`textfilter.cpp:9`) and
  `UTF8LeadByteHandler` reads `codepoint_decoded_length[lead]` (`:347`) - the same constexpr
  table the `utf8` code page and `utf8iterator.h` read, so no second length switch exists here.
- `TextInputFormat` (`textfilter.h:11-19`) has 6 values and `SetInputFormat` (`:28`) forces one,
  but `Reset` pins `m_inputFormat = TextInputFormat::ascii` (`textfilter.cpp:76`) whatever was set.
- `EstimateOutputCount` (`textfilter.cpp:88-112`) sizes the write grant per `m_inputFormat`:
  utf8 `(inputCount * 3) >> 1` (`:100`), utf16 `>> 1` (`:104`), utf32 `>> 2` (`:108`), ascii as
  input, always `+ 1` (`:111`) - an over-estimate on every auto-detected path, because no
  supported encoding exceeds one code point per byte.
- `DecodeToUTF32` (`:57-62`) runs the handler chain until one returns false, then accounts:
  `WriteAcknowledge(m_writeCount)` or a count-less `WriteReject()` that drops the whole granted
  block (`:60`); `ReadAcknowledge(m_inputIndex)` or `ReadReject(m_inputSize)` (`:61`).
- The judge compiles both named `.cpp` (`CMakeLists.txt:3-4`) into a working dll with no warning:
  the `C4701: potentially uninitialized local variable 'codePoint' used` that sat inside
  `UTF8FollowByteHandler` was closed at `commit:e9e4cd1e` by `uint32_t codePoint = 0`
  (`textfilter.cpp:400`).
- It is the only filter in the region with configured, linked consumers: the
  `test/components/protocols/yaml` target (`CMakeLists.txt:15`, configured at
  `test/CMakeLists.txt:132`), the `test/components/formats/json` target
  (`test/components/formats/json/CMakeLists.txt:17`, configured at `test/CMakeLists.txt:123`),
  whose `jsonreader.h:14` includes `textfilter.h` and holds two `UnicodeTextFilter` members
  (`:53`, `:87`), and the `test/components/protocols/yaml/generator` target (`CMakeLists.txt:19`,
  configured at `test/CMakeLists.txt:133`).
- Link line is a quintet `qor_module qor_host qor_text qor_signals qor_pipeline`
  (`CMakeLists.txt:14`) - unlike the filter-family trio, it pulls `qor_host` and `qor_text`,
  matching `docs/agent/repo_map.md:88` and `docs/agent/deps.dot:109`.
- No unit test touches the filter directly: the pipeline test rows at `test/CMakeLists.txt:63-67`
  cover stdinsource/stdoutsink/ifstreamsource/ofstreamsink and the only filter test file
  (`test_httpfilter.cpp`, `:68`) is commented out - it is exercised only through the json, yaml
  and yaml-generator targets.
- `docs/agent/purposes.md:89` groups it with the four filter siblings under "pipeline filters
  (inline buffer+function)" - the wrong shape for this one, which is an `InlineProcessor` with a
  27-state machine, and the folder carries no `purpose.md` of its own.

## Failure modes

- Grant-refusal spin: `Process` (`textfilter.cpp:24-36`) loops while `readTarget > 0` and both
  buffer capacities are positive, but if `ReadRequest` (`:41`) or `WriteRequest` (`:46`) returns
  null, `SetupState` (`:64-72`) zeroes `m_inputIndex` again and the loop body progresses by
  nothing - the reject logic lives in `DecodeToUTF32`, which a null grant never reaches.
- One corrupt byte recodes the remainder: `ErrorHandler` (`:426-456`) resumes mid-stream as
  ASCII or UTF-8 per `m_inputFormat`, and the class exposes no error flag anywhere
  (`textfilter.h:69-81` is the full member list), so corrupted UTF-16/32 data past the bad byte is
  silently reinterpreted - `m_replacementCodePoint` `0xFFFD` (`:81`) is the only visible trace.
- The UTF-8 path's uninitialized code point is closed: the judge compiles clean because
  `commit:e9e4cd1e` writes `codePoint = 0` before the decode switch (`:400`); the old `C4701` at
  pre-fix `:413` no longer reproduces.
- `Reset` discards an explicit format: `SetInputFormat` then any `Reset` re-pins to `ascii`
  (`:76`), so a caller forcing `leutf16` gets BOM auto-detection back after a reset - and a
  no-BOM first byte re-pins to `utf8` anyway (`:147`).
- The sizing invariant is silent: the per-format divisors at `:100-108` are safe only while every
  supported encoding packs at most one code point per byte; nothing in the file asserts it, so a
  future expanding mode would under-allocate the granted block written through `m_space` (`:46`)
  with no bounds check in sight.

## See also

[[qor_module]] [[qor_host]] [[qor_text]] [[qor_signals]] [[qor_pipeline]]
