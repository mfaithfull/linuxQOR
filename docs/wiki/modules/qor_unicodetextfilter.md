---
Type: WikiPage
PageType: module
Title: "qor_unicodetextfilter"
Target: qor_unicodetextfilter
Status: current
LastVerified: 2026-11-25
Claims: 15
Summary: "The group's only type-changing filter and the region's only filter with configured consumers: a 640-line BOM-sniffing byte-to-UTF-32 state machine of 27 handlers that defaults to UTF-8 NoBOM, whose judge compiles clean since the C4701 codePoint fix."
Anchors:
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter, symbol: qor_unicodetextfilter, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/CMakeLists.txt, symbol: qor_unicodetextfilter, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/CMakeLists.txt, anchor: commit:e9e4cd1e475e95d18f7e7a771ea6aee3bb972e71, verified: 2026-11-25 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/textfilter.h, symbol: UnicodeTextFilter, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/pipeline/filters/unicodetextfilter/textfilter.cpp, symbol: UnicodeTextFilter::FirstByteHandler, verified: 2026-11-25 }
  - { kind: in-tree, path: test/components/formats/json/CMakeLists.txt, symbol: qor_unicodetextfilter, verified: 2026-11-18 }
  - { kind: in-tree, path: test/components/protocols/yaml/CMakeLists.txt, symbol: qor_unicodetextfilter, verified: 2026-11-18 }
Sources:
  - hook-e9e4cd1e47-qor_unicodetextfilter
Judges:
  - cmake --build cmakebuild --target qor_unicodetextfilter --parallel 8
---

# qor_unicodetextfilter

Configured at `src/components/data/pipeline/filters/CMakeLists.txt:5`; the folder is 4 files,
754 lines: 14-line `CMakeLists.txt`, 86-line `textfilter.h`, 640-line `textfilter.cpp`, and
`qor_unicodetextfilter.cpp` at 14 lines - a real `ThisModule()` bootstrap here, unlike the
linereader sibling's 0-byte one. It is the heaviest of the five filter folders by a wide margin,
and `FEATURES.md` carries no row for it: the table names the base64 filters (`:49`, `:50`),
jpeg (`:101`) and pipeline itself (`:68`), but never this target.

- `UnicodeTextFilter : public pipeline::InlineProcessor<uint32_t, byte>` (`textfilter.h:21`)
  takes bytes in and emits UTF-32 code points out - the only filter in this family that changes
  type; the ctor seeds 128/128 buffers plus `m_nextHandler = FirstByteHandler`
  (`textfilter.cpp:12-13`).
- The decoder is a byte state machine: 27 private `bool Handler()` members (`textfilter.h:39-65`)
  driven through a member function pointer `m_nextHandler` (`:67`); `FirstByteHandler`
  (`textfilter.cpp:113`) fans out on BOM prefix to UTF-32BE (`:125`), UTF-8 (`:130`), UTF-16BE
  (`:135`), the LE pair (`:140`), and since `commit:e9e4cd1e` the no-BOM default is UTF-8, not
  ASCII (`:146-147`); `ErrorHandler` (`:425`) re-enters the stream at `ASCIIHandler` (`:436`) or
  `UTF8LeadByteHandler` (`:439`).
- `TextInputFormat` (`textfilter.h:11-19`) has 6 values and `SetInputFormat` (`:28`) forces one,
  but `Reset` pins `m_inputFormat = TextInputFormat::ascii` (`textfilter.cpp:75`) whatever was set.
- `EstimateOutputCount` (`textfilter.cpp:87-111`) sizes the write grant per `m_inputFormat`:
  utf8 `(inputCount * 3) >> 1` (`:99`), utf16 `>> 1` (`:103`), utf32 `>> 2` (`:107`), ascii as
  input, always `+ 1` (`:110`) - an over-estimate on every auto-detected path, because no
  supported encoding exceeds one code point per byte.
- `DecodeToUTF32` (`:56-61`) runs the handler chain until one returns false, then accounts:
  `WriteAcknowledge(m_writeCount)` or a count-less `WriteReject()` that drops the whole granted
  block (`:59`); `ReadAcknowledge(m_inputIndex)` or `ReadReject(m_inputSize)` (`:60`).
- The judge compiles both named `.cpp` (`CMakeLists.txt:3-4`) into a working dll with no warning:
  the `C4701: potentially uninitialized local variable 'codePoint' used` that sat inside
  `UTF8FollowByteHandler` was closed at `commit:e9e4cd1e` by `uint32_t codePoint = 0`
  (`textfilter.cpp:399`).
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

- Grant-refusal spin: `Process` (`textfilter.cpp:29-32`) loops while `readTarget > 0` and both
  buffer capacities are positive, but if `ReadRequest` (`:40`) or `WriteRequest` (`:45`) returns
  null, `SetupState` (`:63-71`) zeroes `m_inputIndex` again and the loop body progresses by
  nothing - the reject logic lives in `DecodeToUTF32`, which a null grant never reaches.
- One corrupt byte recodes the remainder: `ErrorHandler` (`:425-455`) resumes mid-stream as
  ASCII or UTF-8 per `m_inputFormat`, and the class exposes no error flag anywhere
  (`textfilter.h:69-81` is the full member list), so corrupted UTF-16/32 data past the bad byte is
  silently reinterpreted - `m_replacementCodePoint` `0xFFFD` (`:81`) is the only visible trace.
- The UTF-8 path's uninitialized code point is closed: the judge compiles clean because
  `commit:e9e4cd1e` writes `codePoint = 0` before the decode switch (`:399`); the old `C4701` at
  pre-fix `:413` no longer reproduces.
- `Reset` discards an explicit format: `SetInputFormat` then any `Reset` re-pins to `ascii`
  (`:75`), so a caller forcing `leutf16` gets BOM auto-detection back after a reset - and since
  `commit:e9e4cd1e` a no-BOM first byte re-pins to `utf8` anyway (`:146`).
- The sizing invariant is silent: the per-format divisors at `:99-107` are safe only while every
  supported encoding packs at most one code point per byte; nothing in the file asserts it, so a
  future expanding mode would under-allocate the granted block written through `m_space` (`:45`,
  `:48`) with no bounds check in sight.

## See also

[[qor_module]] [[qor_host]] [[qor_text]] [[qor_signals]] [[qor_pipeline]]
