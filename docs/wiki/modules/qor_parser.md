---
Type: WikiPage
PageType: module
Title: "qor_parser"
Target: qor_parser
Status: current
LastVerified: 2026-12-06
Claims: 15
Summary: "The grammar framework 32 other CMakeLists link - 9 exported state classes, a template half (combinators plus 15 RFC5234 productions) and 17 tokens; it has no test target of its own, one of its 11 .cpp compiles nothing, and the judge is compile-only."
Anchors:
  - { kind: in-tree, path: src/components/data/parser, symbol: qor_parser, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/parser/CMakeLists.txt, symbol: qor_parser, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/parser/CMakeLists.txt, anchor: commit:fe85cade0b459f9e3f02e3b69d7f1bb308f8b921, verified: 2026-11-21 }
  - { kind: in-tree, path: src/components/data/parser/CMakeLists.txt, anchor: commit:b17b0ac021570618948bc4c60b5ea1f7f6d89048, verified: 2026-11-22 }
  - { kind: in-tree, path: src/components/data/parser/CMakeLists.txt, anchor: commit:51e0107fa24b2f20d63442efcb43f081b7f2163c, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/data/parser/parser.h, symbol: Parser, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/data/parser/parser.h, symbol: DrainParse, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/data/parser/parser.h, symbol: m_nodes, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/parser/parser.h, symbol: m_stateCache, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/parser/CMakeLists.txt, anchor: commit:65e93f974915d54547becd3c9eb539a71f9a9b64, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/data/parser/CMakeLists.txt, anchor: commit:5d30c4c465d682bfde0d357358f2afe596e35f58, verified: 2026-12-02 }
  - { kind: in-tree, path: src/components/data/parser/CMakeLists.txt, anchor: commit:5b50f1e09e74798d4632246208cfd614018e0d74, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/parser/state.h, symbol: ParserState, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/parser/states/rfc5234.h, symbol: ALPHA, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/parser/states/sequence.h, symbol: Sequence_t, verified: 2026-11-18 }
Sources:
  - hook-fe85cade0b-qor_parser
  - hook-b17b0ac021-qor_parser
  - hook-51e0107fa2-qor_parser
  - hook-65e93f9749-qor_parser
  - hook-5d30c4c465-qor_parser
  - hook-5b50f1e09e-qor_parser
Judges:
  - cmake --build cmakebuild --target qor_parser --parallel 8
---

# qor_parser

"General parser state machine; derived from qor_workflow w/ Parse/FinalParse"
(`docs/agent/purposes.md:76`), and the folder explains itself at length: "The Parser class is
derived from qor::Workflow but doesn't use the standard Run function. It adds Parse and FinalParse
instead" (`src/components/data/parser/purpose.md:2-3`). The folder is 34 files - 11 `.cpp`
(976 lines), 19 `.h` (1,367), three `purpose.md` (157 lines total) and a 22-line `CMakeLists.txt`;
it builds SHARED.

- The widest fan-in in this group so far: 32 of the tree's 297 `CMakeLists.txt` under `src`,
  `test` and `examples` name the target - its own (`:1`, `:3`), the sinks `parsersink:13` and
  `deserializersink:13`, `qor_jsondata` (`json/CMakeLists.txt:43`), `qor_css`
  (`css/CMakeLists.txt:33`), `qor_resources` (`framework/data/resources/CMakeLists.txt:23`),
  `qor_yaml` (`protocols/yaml/CMakeLists.txt:163`), `qor_uri` (`:14`), `qor_jip` (`:15`),
  `qor_echo` (`:16`), `qor_http` (`:69`), and test/example consumers such as
  `test/components/formats/json/CMakeLists.txt:17`,
  `test/components/formats/css/CMakeLists.txt:15`,
  `test/components/protocols/yaml/CMakeLists.txt:14`,
  `test/components/protocols/http/CMakeLists.txt:16`,
  `test/components/httphandlers/CMakeLists.txt:9`,
  `test/components/io/network/clients/http/CMakeLists.txt:9`,
  `examples/advanced/httpserver/CMakeLists.txt:18`,
  `examples/advanced/jsonrpcserver/CMakeLists.txt:16`,
  `examples/intermediate/server/CMakeLists.txt:16`, and
  `examples/intermediate/client/CMakeLists.txt:13`.
- `add_library` (`:3-11`) names 11 `.cpp`, the folder holds exactly 11 and
  `cmakebuild/src/components/data/parser` holds 11 `.obj` - but one of them compiles nothing:
  `states/specific.cpp:10-12` is an empty `qor::data::parser` namespace, because `Specific` is a
  template (`states/specific.h:14`) and this TU instantiates none.
- Nine exported classes at 10 marker sites: `Parser` is marked twice (forward declaration
  `state.h:20`, definition `parser.h:18`), `ParserState` (`state.h:24`) and the combinators
  `Sequence` (`states/sequence.h:12`), `OneOrMore` (`oneormore.h:12`), `ZeroOrMore`
  (`zeroormore.h:12`), `Optional` (`optional.h:12`), `AnyOneOf` (`anyoneof.h:12`),
  `AnyOneOfSet` (`anyoneofset.h:13`), `OneOfAByteRange` (`oneofarange.h:12`); `QOR_PARSER` is
  defined PRIVATE by this target alone (`CMakeLists.txt:16`).
- The template half carries no marker and no `.cpp`: the twins `Sequence_t` (`sequence.h:29`),
  `AnyOneOf_t` (`anyoneof.h:27`), `OneOfARange_t` (`oneofarange.h:25`), `ZeroOrMore_t`
  (`zeroormore.h:29`), `Specific` (`specific.h:14`), `deferred` (`deferred.h:12`) and `AcceptAll`
  (`state.h:49-50`), plus the 15 RFC 5234 core productions in `states/rfc5234.h` - `CR` (`:20`)
  through `ALPHA` (`:269`) - which the `json` grammar states derive from.
- The token space is 17 names with a sentinel: `enum class eToken` (`tokens.h:13-33`) fixes only
  `Lexical = 1` (`:15`), `Max` ends the list (`:32`), and the `tokenNames` map (`:35-53`) has 17
  rows; `qor_jsondata` numbers its own `jsonToken` enum from `eToken::Max + 1ull`
  (`src/components/data/formats/json/parser/tokens.h:21`).
- `Parser` is a workflow object: it derives from `Fastflow` (`parser.h:18`,
   `src/framework/app/workflow/fastflow.h` included at `:11`), exposes `Parse`/`FinalParse`/
   `DrainParse` (`:36-38`) and `Reset` (`:39`) instead of `Run`, keeps a node stack (`m_nodes`, `:55`)
   and a per-token state cache (`m_stateCache`, `:56`; `GetStateCache` `:44`), and answers
   `HasNodes()` (`:35`, inline `!m_nodes.empty()`) so `Fail` paths can check the stack before
   peeking `TopNode` - the comment at `:32-34` records that a failed parse can unwind the stack
   completely before the outermost state's `Fail` runs. `DumpTokenStack` is private (`:46`) and
   debug-only in the body (`parser.cpp:122-134`). `Parser::Reset`
   (`parser.cpp:228-240`) discards error/final/complete flags, the result, the step stack, the node
   stack and the whole state cache so one Parser can be reused for a fresh document - it landed at
   `commit:b17b0ac021` together with the `Drain` stall break, which `commit:e16928a6d2` narrowed to
   fire only while the `MORE_DATA`-parked step is still the one on top (`parser.cpp:88-94`).
   `ParserState` is a `fastflow::Step` (`state.h:24`) with `Prepare`/`Emit`/`Fail` (`:39-41`) and
   `UnwindNodes` (`:43`, body `state.cpp:98-105`), which pops the parser's node stack back to the
   state's own token - added at `commit:51e0107fa2`.
- `Parser` separates a live parse from a drain: `DrainParse()` (`parser.h:38`, body
   `parser.cpp:210-222`) calls `SafeParse(true)` (`parser.h:50`, `parser.cpp:136-181`) so states that
   need no further octets can complete without marking the parse final, while states waiting for
   octets stay parked.
- `commit:51e0107fa2` made the combinator states reusable: `AnyOneOfSet` resets `m_it` and
  `m_index` after a successful match (`anyoneofset.cpp:50-51`) and nulls `m_set` in its
  destructor (`:85`), and `ZeroOrMore::Leave`/`ZeroOrMore_t::Leave` no longer call `Fail()` on a
  `FAILURE` result - they always answer `SUCCESS` and `Emit()` when the token is above
  `eToken::Lexical` (`zeroormore.cpp:57-63`, `zeroormore.h:72-78`).
- The folder is the only component folder here with its own `purpose.md` (107 lines): "every
  grammar production gets it's own class, closely matching the ABNF" (`:20-21`), and a production
  census - "JSON has about 30 productions, YAML 1.2.2 has 211, Powershell > 300" (`:107`).
  Three agent docs call it framework ground: the `purposes.md:77` row,
  `docs/agent/parsers.md:59` "`qor_parser` (the framework)" and the core-dep rule
  `docs/agent/add_module.md:42`.
- The judge command is `cmake --build cmakebuild --target qor_parser --parallel 8`; it names no
   artifact file, so the instrument cannot date it from a build output. The current `parser.cpp`
   includes `<iostream>` (`:7`), `<cstdio>` (`:8`) and `<typeinfo>` (`:9`), and those are its only
   C includes.

## Failure modes

- The target has no test target of its own and the judge only compiles: correctness is exercised
  only through consumers' tests (`test/components/formats/json/CMakeLists.txt:17`,
  `test/components/protocols/yaml/CMakeLists.txt:14`), and no test executable is one of the 90
  covered module targets - so a green `qor_parser` page says the framework builds, never that a
  grammar parses.
- Inserting an `eToken` renumbers every downstream grammar: the enum fixes only `Lexical = 1`
  (`tokens.h:15`), so every later value - and the whole `jsonToken` range starting at `Max + 1`
  (`json/parser/tokens.h:21`) - shifts across the dll boundary; `Diagnostic` (`parser.h:42`) can
  name tokens only through the 17-row map (`tokens.h:35-53`) and prints nothing for grammar
  tokens.
- Marked runtime and template twin sit side by side - `Sequence` (`sequence.h:12`) and
  `Sequence_t` (`:29`) - grammars mix both (`json` states derive from the `_t` versions), and no
  instrument checks that the exported class and its twin still behave alike.
- `AcceptAll` ships with its own warning - "Don't use this in practice as it will consume all the
  rest of any data" (`state.h:51`) - and nothing enforces it; one miswired state silently drains
  the stream, and this target's compile-only judge cannot see it.
- The `HasNodes()` guard is a convention, not an enforced contract: ten `qor_jsondata` states check
  it in `Fail()` (`array.cpp:81` and nine more), but `TopNode()` (`parser.h:31`) still peeks an
  empty stack unchecked, and no instrument catches a state that forgets the guard.

## See also

[[qor_module]] [[qor_host]] [[qor_thread]] [[qor_sync]] [[qor_injection]] [[qor_workflow]]
[[qor_pipeline]] [[qor_jsondata]] [[qor_parsersink]] [[qor_yaml]] [[qor_http]] [[qor_uri]]
[[qor_jip]] [[qor_echo]] [[qor_css]]
