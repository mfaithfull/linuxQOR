---
Type: WikiPage
PageType: module
Title: "qor_jsondata"
Target: qor_jsondata
Status: current
LastVerified: 2026-12-22
Claims: 14
Summary: "The RFC 8259 grammar in one dll - 17 parser states, 11 generator states, a header-only model and a JSON<->Property conversion half; all 30 sources compile, but the index row prints 5 of the 13 link libraries and the umbrella header has zero consumers."
Sources:
  - hook-f80b0c56a2-qor_jsondata
  - hook-4994fee526-qor_jsondata
  - hook-5d30c4c465-qor_jsondata
  - hook-bed4ade0ad-qor_jsondata
Anchors:
  - { kind: in-tree, path: src/components/data/formats/json, symbol: qor_jsondata, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/formats/json/CMakeLists.txt, symbol: qor_jsondata, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/formats/json/CMakeLists.txt, anchor: commit:f80b0c56a2664c7a38e9eee27a3676d3918752aa, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/data/formats/json/CMakeLists.txt, anchor: commit:4994fee526dfd3120522bc5bac0e861dac44f83b, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/data/formats/json/CMakeLists.txt, anchor: commit:5d30c4c465d682bfde0d357358f2afe596e35f58, verified: 2026-12-02 }
  - { kind: in-tree, path: src/components/data/formats/json/CMakeLists.txt, anchor: commit:bed4ade0ad6f3d6ef64ee75d1bc6578f8a04c1e4, verified: 2026-12-21 }
  - { kind: in-tree, path: src/components/data/formats/json/qor_json.cpp, symbol: ThisModule, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/formats/json/parser/tokens.h, symbol: jsonToken, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/formats/json/parser/helpers.h, symbol: GetTokenName, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/formats/json/conversion/conversion.h, symbol: canBePropertyConverted, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/data/formats/json/model/value.h, symbol: FromProperty, verified: 2026-11-30 }
  - { kind: in-tree, path: src/framework/data/resources/CMakeLists.txt, symbol: qor_jsondata, verified: 2026-11-18 }
Judges:
  - cmake --build cmakebuild --target qor_jsondata --parallel 8
---

# qor_jsondata

"JSON data handling (formats/json)." (`docs/agent/purposes.md:74`), and the writing half describes
itself: "The writing half of the JSON format, mirroring `parser/`" with "Grammar per RFC 8259:
value = string / number / true / false / null / object / array"
(`src/components/data/formats/json/generator/purpose.md:1-3`, `:13-15`). The folder is 123 files -
a 43-line `CMakeLists.txt`, 30 `.cpp` (2,891 lines), 89 `.h` (2,740 lines), a 15-line generator
purpose, a 95-line generator `status.md` and a 10-line conversion purpose; it builds SHARED and is
configured by `add_subdirectory(json)` at `src/components/data/formats/CMakeLists.txt:1`.

- 8 of the 287 `CMakeLists.txt` under `src`, `test` and `examples` name the target: its own
  declaration (`src/components/data/formats/json/CMakeLists.txt:1`, `:3`), the framework consumer
  `qor_resources` (`src/framework/data/resources/CMakeLists.txt:23`), the three json test
  executables (`test/components/formats/json/CMakeLists.txt:17` and `:24`,
  `test/components/formats/json/generator/CMakeLists.txt:18` and
  `test/components/formats/json/conversion/CMakeLists.txt:18`), the `qor_jip` library
  (`src/components/protocols/jip/CMakeLists.txt:15`), the `QORTestJip` executable
  (`test/components/protocols/jip/CMakeLists.txt:11`) and the `jsonrpcserver` example
  (`examples/advanced/jsonrpcserver/CMakeLists.txt:16`). The index row
  (`docs/agent/repo_map.md:82`) prints only the first 5 of the 13 libraries on the real link line
  (`CMakeLists.txt:42-43`); `qor_workflow qor_pipeline qor_parser qor_issue qor_error qor_log
  qor_generator qor_codec` - the data-flow half of the closure plus the codec link - are absent
  from the row.
- Every source in the folder compiles: `add_library` (`:3-32`) names 30 `.cpp` and the folder holds
  exactly 30, and `cmakebuild/src/components/data/formats/json/qor_jsondata.dir` holds 30 `.obj`
  including `conversion.obj` - the six colliding `_true`/`_false`/`_null` names (parser and
  generator states) land in subfolders. The other 93 files include 89 headers, and two of the three
  sub-trees are header-only: `model/` is 21 `.h` and 0 `.cpp` (`model/valuemodel.h:21`
  `class ValueModel`, `model/object.h:12` `class Object`), and `parser/nodes/` is 21 `.h` and
  0 `.cpp`.
- A third half is the JSON model <-> `qor::Property` bridge: `conversion/conversion.h` declares
  `canBePropertyConverted(Value&)`, `canBeJSONConverted(const qor::Property&)` and
  `MaxConversionDepth = 64` (`conversion.h:16-22`), and `model/value.h` adds
  `Value::FromProperty(const qor::Property&)` (`:33`) and `Value::ToProperty()` (`:43`); all four
  carry `qor_pp_module_interface(QOR_JSON)` and live in `qor::data::model::json`.
  `conversion/conversion.cpp` (523 lines) walks the model against the Property tree and includes
  `src/qor/property/property.h`, but there is no `qor_property` link target, so the
  `qor_property -> qor_jsondata` order the headers assert is an include order, not a link edge -
  `qor_jsondata`'s link line (`CMakeLists.txt:42-43`) names no property library.
- Two namespaces and one shared token marker - the parser states live in
  `qor::data::parser::json`
  (`parser/tokens.h:17`) and the generator states in `qor::data::generator::json`
  (`generator/generator.h:7`); 17 + 11 = 28 state classes each write
  `qor_pp_module_interface(QOR_JSON)` (`parser/states/_4/value.h:12`,
  `generator/states/_value.h:18`), and `QOR_JSON` is defined PRIVATE by exactly this
  `CMakeLists.txt:37`. The node headers `parser/nodes/plus.h` and `minus.h` sit in the parser
  namespace too (`:12` each) with destructors `~PlusNode` (`plus.h:18`) and `~MinusNode`
  (`minus.h:19`). The `model/` classes carry no marker at all.
- The folder holds three files named `object.h` and all three have consumers:
  `model/object.h` (29 lines), `parser/nodes/object.h` (23) and `parser/states/_3/object.h` (25) -
  e.g. `src/framework/data/resources/types/json/jsonresource.h:12` and
  `test/components/formats/json/jsoncompare.h:21`.
- `jsonparser.h` (42 lines) is an umbrella that includes 29 state headers (`:7-35`) and is included
  by 0 files in `src`, `test` or `examples`: every consumer names states by hand instead -
  `src/framework/data/resources/types/json/reader.h:7-10` takes `parser/tokens.h`,
  `parser/states/_3/object.h`, `parser/nodes/object.h` and `model/object.h` separately.
- `parser/helpers.h` (99 lines) is included by exactly one compilation unit,
  `parser/states/_1/array.cpp:13` (`#include "../../helpers.h"`) - and `GetTokenName` (`helpers.h:12`)
  is a non-static, non-inline free function in that header.
- The token vocabulary is one enum plus one map: `jsonToken` (`parser/tokens.h:19-52`) starts at
  `eToken::Max + 1ull` (`:21`, comment `//19`) and carries 31 members; `jsonTokenNames`
  (`:54-86`) is a `static const std::map` with 31 matching entries, in a header - a per-TU copy.
- Ten grammar states guard their `Fail()` node-stack peek on `Parser::HasNodes()`:
  `array.cpp:81`, `escapesequence.cpp:92`, `exp.cpp:103`, `unicodesequence.cpp:91`,
  `fraction.cpp:99`, `integer.cpp:92`, `member.cpp:96`, `object.cpp:89`, `string.cpp:106`,
  `value.cpp:175` - a failed parse can unwind the stack completely before the outermost state's
  `Fail` runs (`src/components/data/parser/parser.h:32-34`).
- The dll is a module by bootstrap, not by content: `qor_json.cpp:10-14` is 15 lines whose body is
  `ThisModule()` returning a static `qor::Module("Querysoft Open Runtime: JSON Module", ...)`, and
   `<buildnumber.h>` is pulled only `#ifdef NDEBUG` (`:5-7`). The tests exist and are configured:
  `test/CMakeLists.txt:134` (`add_subdirectory(components/formats)`) brings `QORTestJSON`
  (`main.cpp` 310 lines, plus `jsoncompare.h` 193, `jsonreader.h` 89, `jsonwriter.h` 92) and
  `QORTestJSONGenerator` (`test_jsongenerator.cpp` 811 lines); both vcxproj exist under
  `cmakebuild/test/components/formats/json`.

## Failure modes

- The judge is a stamp, not a parse: `qor_jsondata.dll` (3,126,272 bytes) and the 30 `.obj` are
  dated 2 Dec 2026 13:18, newer than the newest source in the folder (`parser/states/_1/array.cpp`
  at 12:53), so green says the 30 TUs compile and link - nothing about the grammar or the
  conversion walks.
- A wrong grammar production still compiles: the state classes are template expressions over the
  [[qor_parser]] combinators - `member final : public Sequence_t< string, Sequence_t<name_separator,
  value> >` (`parser/states/_3/member.h:15`) - and no judge runs the parse; the only executable
  check is `QORTestJSON`, which this leaf's single judge does not run.
- The single `helpers.h` inclusion is load-bearing: a second state `.cpp` that included it would
  give `GetTokenName` two external definitions (`helpers.h:12`) and only the link step of some
  future build would say so; nothing in the tree records that `array.cpp:13` is load-bearing.
- `docs/agent/repo_map.md:82` is not the dependency list: acting on its 5 libraries instead of the
  13 at `CMakeLists.txt:42-43` drops the page's own `Judges` dependency direction - the instrument
  (`wiki-census targets`) reads the CMakeLists, so the index drift is quiet.

## See also

[[qor_module]] [[qor_host]] [[qor_current]] [[qor_sync]] [[qor_injection]] [[qor_workflow]]
[[qor_pipeline]] [[qor_resources]] [[qor_text]] [[qor_property]] [[qor_parser]] [[qor_generator]]
[[qor_ttf]] [[qor_jip]]
