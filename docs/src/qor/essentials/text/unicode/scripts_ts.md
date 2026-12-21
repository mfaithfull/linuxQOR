# scripts_ts.h contract

The ported TS/KBTS script vocabulary, moved unmodified from
`qor_textshaping` (`shaping/definitions.h` and `shaping/engine/pipeline.cpp`)
into `qor_unicode` as the Q-1 ultra-narrow re-home (docs/qor_text_opportunities.md
§7 item 2, decision §8). It carries three things:

- `TS_script_tag` (`uint32_t`) and `TS_script_tag_enum`: the 178 OpenType
  script tags plus `DONT_KNOW` / `DEFAULT` / `DEFAULT2`, packed by
  `QOR_PP_TS_FOURCC`.
- `TS_script` (`uint32_t`) and `TS_script_enum`: the 178 ordinal script ids
  plus `DONT_KNOW` / `COUNT` and `DEFAULT` / `DEFAULT2`.
- `TS_ScriptTagToScript`: the tag→ordinal lookup, a self-contained switch over
  the two enums. Unrecognised tags fall through `default: break;` and return
  `QOR_PP_TS_SCRIPT_DONT_KNOW`.

## Contract

- Values are preserved exactly: every enumerator name and value moved verbatim,
  `TS_script` stays `uint32_t`, and the lookup keeps its `default: break;`.
  Any change to these values is a value-space change, not a re-home.
- `QOR_PP_TS_FOURCC` packs four characters with the first argument in the low
  byte — the reverse of `qor::unicode::make_tag` (`scripts.h`). It is not a
  drop-in for `make_tag`; the tag constants keep the macro verbatim. The macro
  is defined once, here, and `shaping/definitions.h` includes this header so
  the language and feature tag enums that remain in shaping still see it.
- This vocabulary coexists with the UCD-faithful `qor::unicode::script`
  (`scripts.h`); the two are deliberately not merged. They differ in 11 names
  and in structure — shaping subdivides Cuneiform into OLD_PERSIAN_CUNEIFORM /
  SUMERO_AKKADIAN_CUNEIFORM / UGARITIC_CUNEIFORM where `script` has one
  CUNEIFORM, which is why the E5 bridge (`TSScriptIdentities` /
  `TSMapScriptIdentity` in shaping's `ucd/tables.cpp`) exists. Consolidating
  them is a deferred value-space change (opportunities doc §8); until then
  `qor_unicode` holds both script enums side by side and
  `TS_ScriptTagToScript` stays a real lookup rather than an identity cast.
- `qor_textshaping` re-exports the typedefs, enum types, enumerators (C++20
  `using enum`) and the function from `shaping/definitions.h`, so every existing
  call site compiles untouched and unqualified.

## Current state

- Moved 21 Dec 2026, unmodified. `qor_textshaping` re-exports the vocabulary;
  `qor_textsegment` (the successor carve) reads the same vocabulary from here.