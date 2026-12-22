---
Type: WikiPage
PageType: module
Title: "qor_css"
Target: qor_css
Status: current
LastVerified: 2026-12-22
Claims: 11
Summary: "CSS stylesheet parser and generator over a CSS object model: a tokenizer filter, grammar states, generator states, exported parse/serialize entries, and a mutation-capable Stylesheet model."
Anchors:
  - { kind: in-tree, path: src/components/data/formats/css/CMakeLists.txt, symbol: qor_css, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/css/CMakeLists.txt, anchor: commit:4117dbb6a079de523e0d7bff3b1d91830a4132bc, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/css/CMakeLists.txt, anchor: commit:e22bfa2c1df676c76c0497874594c60af05b3270, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/css/CMakeLists.txt, anchor: commit:bed4ade0ad6f3d6ef64ee75d1bc6578f8a04c1e4, verified: 2026-12-21 }
  - { kind: in-tree, path: src/components/data/formats/css/cssparse.h, symbol: parseStylesheet, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/css/cssparse.h, symbol: serializeStylesheet, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/css/model/stylesheet.h, symbol: Stylesheet, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/css/parser/tokenizerfilter.h, symbol: CssTokenizerFilter, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/css/generator/states/_stylesheet.h, symbol: _stylesheet, verified: 2026-12-06 }
  - { kind: in-tree, path: test/components/formats/css/CMakeLists.txt, symbol: QORTestCSS, verified: 2026-12-06 }
Sources:
  - hook-4117dbb6a0-qor_css
  - hook-e22bfa2c1d-qor_css
  - hook-bed4ade0ad-qor_css
Judges:
  - cmake --build cmakebuild --target qor_css --parallel 8
  - cmakebuild/src/components/data/formats/css/Debug/qor_css.dll
---

# qor_css

The folder's `purpose.md` states the design the code keeps: a CSS stylesheet
parser and generator over a CSS object model, mirroring the parser/generator/model
shape of `qor_json`. The wiki page carries the source's spec pointers as a
reference, not as copied prose.

- The library declaration is a 35-line `CMakeLists.txt`: `set(target qor_css)`
  (`:1`), `add_library(${target} SHARED ...)` (`:3-22`) over 21 TUs, PRIVATE
  `QOR_CSS` and version macros (`:27-30`), and a 19-library link line
  (`:32-35`) ending in the string, parser, generator, and sink/source pipeline
  pieces plus `qor_text` and `qor_codec`.
- The folder is 69 files: 21 `.cpp` (4,526 lines), 47 `.h` (2,863 lines), and
  `purpose.md` (16 lines). The subfolders are `model` (15 files: 2 `.cpp`,
  13 `.h`), `parser` (33 files: 10 `.cpp`, 23 `.h`, including the shared
  `parser/helpers.h` and `parser/states/_2/rulehelpers.h`), and `generator`
  (14 files: 7 `.cpp`, 7 `.h`).
- `css.h` is the public umbrella: it includes 13 model headers plus `cssparse.h`
  (`:10-23`) and opens an empty `qor::data::css` namespace (`:25-29`). The module
  TU `css.cpp` registers `ThisModule` (`:15-19`) and includes `cssparser.h` and
  `cssgenerator.h` (`:12-13`), which are umbrella headers for the internal parser
  and generator state families.
- `cssparse.h` exports seven entries (`:24-51`): `parseDeclarationList`,
  `serializeDeclarationList`, `parseSelector`, `parseComponentValues`,
  `serializeComponentValues`, `parseStylesheet`, and `serializeStylesheet`.
  Stylesheet parsing runs the tokenizer chain plus the `_1/stylesheet` grammar;
  serialization drives the generator states.
- The model root is `Rule` (`model/rulemodel.h:37`) with `RuleType`
  (`:18-23`) and `AtRuleKind` (`:27-35`): qualified rules, at-rules, comments,
  and generic plus five typed at-rule kinds. `Stylesheet`
  (`model/stylesheet.h:22`) owns `m_rules` (`:62`) and carries the mutation API
  `insertRule`, `appendRule`, `deleteRule`, `clearRules`, and a text convenience
  overload (`:38-60`).
- The tokenizer is `CssTokenizerFilter` (`parser/tokenizerfilter.h:18`), an
  `InlineProcessor<cssTokenValue, uint32_t>` with an arena (`:29-30`) and a
  handler-table machine (`:65-85`). The grammar states sit under
  `parser/states/_1`, `_2`, and `_3`, with node adapters under `parser/nodes`.
- The generator exports seven `GeneratorState` subclasses: `_text`,
  `_declaration`, `_qualifiedrule`, `_atrule`, `_stylesheet`,
  `_declarationlist`, and `_componentvalue` (`generator/states/*.h`).
- The test app is `QORTestCSS` (`test/components/formats/css/CMakeLists.txt:1`):
  7 TUs (`:5`) - `main.cpp` 30, `parse_tests.cpp` 528, `roundtrip_tests.cpp` 200,
  `selector_tests.cpp` 349, `componentvalue_tests.cpp` 198,
  `atarule_tests.cpp` 251, `mutation_tests.cpp` 119 - linking `qor_css` with the
  parser, generator, and pipeline chain (`:12-16`).
- The judge build is green: `cmake --build cmakebuild --target qor_css --parallel 8`
  exits 0, and `cmakebuild/src/components/data/formats/css/Debug/qor_css.dll`
  exists.

## Failure modes

- At-rule typing is selective: `AtRuleKind` names `Media`, `Import`, `FontFace`,
  `Keyframes`, and `Supports`, but every other at-keyword remains `Generic`
  (`model/rulemodel.h:27-35`), so a claim about typed preludes only anchors for
  the five named kinds.
- Selector and component-value syntax errors throw `qor::Serious`
  (`cssparse.h:31-42`), while stylesheet parsing uses the grammar's recovery
  path; a caller that expects malformed input to be repaired rather than thrown
  must choose the right entry point.

## See also

[[qor_parser]] [[qor_pipeline]] [[qor_generator]] [[qor_html]]
