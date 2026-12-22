# api contract

api.h is qor_textsegment's exported segmentation API (qor_text_plan_3 D-1, §2.4). It is
the first cross-DLL `TS_*` surface: every function another module consumes carries
`qor_pp_module_interface(QOR_TEXTSEGMENT)` — dllexport when this module is compiled,
dllimport in qor_textshaping, the reference tools and qor_text. The header carries
declarations only and has no bodies.

Contents:

- **Text-property guessing** — `TS_GuessTextProperties{,Utf32,Utf8}`: a quick
  mono-script, mono-direction guess that stops at the first glyph with a strong
  script/direction.
- **Break-engine entry points** — `TS_BreakBegin`, `TS_BreakAddCodepoint`,
  `TS_BreakEnd`, `TS_Break` and the one-shot `TS_BreakEntireString{,Utf32,Utf8}`.
- **Codec bridge (§4.2)** — `TS_DecodeUtf8` and the `TS_decode` result type it returns
  live in segment until the deferred codec consolidation rejoins the family in
  qor_codec. `TS_DecodeUtf16` and `TS_EncodeUtf8` stay in shaping's codec/utf. The
  bridge is deliberate and temporary and must not spread.
- **Vocabulary check** — `TS_ScriptDirection`: maps Arabic and Hebrew to RTL and every
  other script to LTR. Pure vocabulary, no shaping-internal data (Q-7).
- **Syllabic-table accessors** — `TSGetIndicSyllabicTransitionEntry`,
  `TSGetMyanmarSyllabicTransitionEntry`, `TSGetKhmerSyllabicTransitionEntry` and
  `TSGetUseTransitionEntry`: the cross-DLL bridge for the syllabic transition tables
  (see classification.md).

Dependencies: configuration.h and definitions.h (the segment type vocabulary). Consumers
reach these declarations either by including this header directly or, in shaping, through
shaping/api.h, which includes it and re-exports the moved names with using-declarations
so existing shaping call sites resolve them unqualified. The break-flag vocabulary these
entry points consume gained `QOR_PP_TS_BREAK_FLAG_SENTENCE` and the config flag
`QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION` (A14, qor_text_plan_6); both are
header constants crossing the seam, and no new exported function was added — the sentence
machine is opt-in through the config flag.

Contract: the marked functions are the module boundary. A function that crosses the DLL
boundary carries the marker on both its declaration and its definition. Data arrays
cannot cross by reference — a dllimport data array produces a plain, non-`__imp_`
reference that fails to link against the import library — so cross-DLL data is bridged
by accessor functions instead.