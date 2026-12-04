---
Type: WikiPage
PageType: module
Title: "qor_sgml"
Target: qor_sgml
Status: current
LastVerified: 2026-12-04
Claims: 13
Summary: "The ISO 8879 SGML kernel as a header-only engine (35 .h, 6.5k lines) behind a one-TU dll: one ConcreteSyntax config drives scanner modes, DTD, structure and emitter; XML and HTML are constexpr profiles that static_assert their own Validate(); QORTestSGML's 8 TUs compile the headers directly and qor_html is the first target to link the library."
Anchors:
  - { kind: in-tree, path: src/components/data/formats/sgml/CMakeLists.txt, symbol: qor_sgml, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/sgml/CMakeLists.txt, anchor: commit:67a116f780e43e28e68f462953d091a7f8b02c3c, verified: 2026-12-01 }
  - { kind: in-tree, path: src/components/data/formats/sgml/CMakeLists.txt, anchor: commit:b0c42d6c535de38d9150200cfb1d39d70cb05954, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/sgml/sgml.h, symbol: parse_sgml, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/sgml/config/concretesyntax.h, symbol: ConcreteSyntax, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/sgml/config/profiles.h, symbol: XML_PROFILE, verified: 2026-12-04 }
  - { kind: in-tree, path: test/components/formats/sgml/CMakeLists.txt, symbol: QORTestSGML, verified: 2026-12-04 }
Sources:
  - hook-67a116f780-qor_sgml
  - hook-b0c42d6c53-qor_sgml
Judges:
  - cmake --build cmakebuild --target qor_sgml --parallel 8
  - cmakebuild/src/components/data/formats/sgml/Debug/qor_sgml.dll
---

# qor_sgml

The folder's own `purpose.md` states the design the code keeps: a configurable SGML
(ISO 8879:1986) markup kernel in which XML and HTML are fixed profiles of the same engine,
not separate parsers - one concrete-syntax config drives every layer.

- The library declaration is a 13-line `CMakeLists.txt`: `set(target qor_sgml)` (`:1`),
  `add_library(${target} SHARED sgml.cpp)` (`:3`) - one TU - stamping `QOR_SGML` and the
  `qor_pp_ver_*` macros PRIVATE (`:8-11`) and linking `qor_module qor_error qor_log` (`:13`).
- The folder is 38 files across nine subfolders (`config`, `dtd`, `emit`, `entities`, `model`,
  `scanner`, `structure`, `text`, `validate`): 1 `.cpp` (95 lines), 35 `.h`
  (6,474 lines), `CMakeLists.txt` and `purpose.md`. The engine is
  header-only - the dll carries only the facade in `sgml.cpp`.
- The public surface is `sgml.h`: `parse` (default `XML_PROFILE`, `:23-26`), `parse_dtd`
  (default `SGMLREF`, `xmlSubset` flag, `:28-32`) and `parse_sgml` (default `SGMLREF`,
  `validate` flag, `:34-38`) are the only three `qor_pp_module_interface(QOR_SGML)` exports;
  `emit` (`:40-67`) is inline and refuses `MinimizeLevel::OmitTag` unless
  `config.Features.OmitTag` is on and the document carries a `Dtd`.
- `sgml.cpp` registers the module (`ThisModule`, `:22-26`) and wires the layers: `parse` is
  `StructureBuilder` + `Scanner` (`:30-39`); `parse_sgml` seeds the predefined entities, runs
  `OmitTagInference` and the `PrologParser` before the builder, and only then optionally
  `ValidateDocument` (`:57-93`) - the prolog/DTD phase completes before content is parsed.
- The config model is `ConcreteSyntax` (`config/concretesyntax.h:26-67`): shun set,
  syntax-reference map, naming rules, general delimiters, short refs, reserved names,
  quantities, capacities, `FeatureUse`, scope and APPINFO, and a `constexpr Validate()`
  (`:40-66`) that rejects duplicate delimiter roles, empty or duplicate short refs, and
  non-positive quantities or capacities.
- `config/profiles.h` builds three `constexpr` profiles and `static_assert`s each one's
  `Validate()` (`:195-197`): `SGMLREF` (`:114-129`) - 34 shun codes, 31 general delimiters,
  31 short refs, 105 reserved names; `XML_PROFILE` (`:165-182`) - no shuns, no short refs,
  no reserved names, `ShortTag = false`, quantities and capacities `INT32_MAX`, CDATA `<![`
  and PI `?>` delimiters; `HTML_PROFILE` (`:184-193`) - `SGMLREF` with `OmitTag`, `ShortTag`
  and `HtmlRawText` on, the raw-text element set supplied by `config/htmlelements.h`.
- `FeatureUse` (`config/features.h:14-31`) gates the SGML feature set - `DataTag`, `OmitTag`,
  `Rank`, `ShortTag` (default on), the three link forms, `Concur`, `SubDoc`, `Formal` - each
  with its max count.
- The scanner is mode-driven: `scanner/scanner.h` plus one header per recognition mode
  (`tagmode.h`, `refmode.h`, `mdmode.h`), a delimiter trie (`delimitertrie.h`) and
  `tokens.h`; the `RecognitionMode` carried on each delimiter row (TAG, REF, MD, PI, LIT,
  GRP, CXT) is what lets one scanner serve every profile.
- The test app is `QORTestSGML` (`test/components/formats/sgml/CMakeLists.txt:1`): 8 TUs
  (`:5`) - `test_sgml` 296, `scanner_tests` 326, `xml_tests` 273, `entity_tests` 359,
  `dtd_tests` 244, `structure_tests` 542, `emit_tests` 421, `main.cpp` 30 - configured at
  `test/CMakeLists.txt:134` through `test/components/formats/CMakeLists.txt:2`.
- The test links the qor core (`:12-13`) but not `qor_sgml`: its TUs include the engine
  headers directly (`scanner/scanner.h`, `dtd/prolog.h`, `emit/emitter.h`,
  `validate/validity.h`), so the fixture suite compiles the header-only engine and the dll's
  three exports are a separate surface.
- `qor_html` is the library's first in-tree consumer:
  `src/components/data/formats/html/CMakeLists.txt:31` links `qor_sgml`. The `QORTestSGML`
  fixture set still compiles the engine from headers without linking the dll.
- The judge build is green: exit 0, `qor_sgml.dll` stamped 2026-12-04 under
  `cmakebuild/src/components/data/formats/sgml/Debug/`.

## Failure modes

- The engine is header-only and unlinked: a config or scanner header change recompiles the
  8 test TUs but no downstream library build can catch a break - only the `QORTestSGML`
  fixture set can, and nothing in the tree runs it as a gate on this target.
- There is no `parser/` folder in the tree: the engine carries no separate parser stage, so a
  claim about a distinct parser stage of this engine has no anchor to stand on.

## See also

[[qor_module]] [[qor_error]] [[qor_log]] [[qor_html]]
