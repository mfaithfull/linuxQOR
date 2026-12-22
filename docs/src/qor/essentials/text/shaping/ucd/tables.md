# ucd/tables contract

The Unicode tables subsystem, extracted from qor_textshaping.h (plan Step C) and
rewritten as a thin adapter over `qor::unicode::UCDFunctions` (Step E; design
`src/qor/essentials/text/Shaping_StepE_design.md`). The `TSGetUnicode*` accessors
keep their signatures, so every call site (`segment/break_engine.cpp`,
`font/glyph_lookup.cpp`, `engine/shaping_ops.cpp`, `engine/driver_support.cpp`,
`core/types.cpp`) is unchanged; their bodies cross into qor_unicode where the data
is raw UCD or exactly derivable, and stay as shaping-local tables where it is not.
The TU holds one file-static `qor::unicode::UCDFunctions TSUnicodeUCD` instance.

Four accessors are derived from `TSUnicodeUCD`, each drift-checked green against
the goldens after substitution: `TSGetUnicodeCombiningClass` (`combining_class()`),
`TSGetUnicodeJoiningType` (`property(JOINING_TYPE)` through a 6-entry re-index map
UCD C,D,L,R,T,U -> KBTS FORCE,DUAL,LEFT,RIGHT,TRANSPARENT,NONE),
`TSGetUnicodeMirrorCodepoint` (`mirroring()`, converting qor_unicode's "return the
codepoint for no mirror" to this module's 0-for-no-mirror convention), and
`TSGetUnicodeScriptExtension` (`script_extensions()`, Step E5). Their retired paged
tables — JoiningType, CombiningClass, ScriptExtension and MirrorCodepoint
`_PageIndices`/`_Data` — and the matching `extern` declarations in `ucd/tables.h`
were deleted in Step E6. `TSScriptExtensions[486]` moved to qor_textsegment
(segment/tables.cpp) with the rest of the segmentation tables: it is the multi-script
run pool the break engine reads, and it is reached cross-DLL through the
`TSGetScriptExtensions()` accessor, because a dllimport data array is not reachable by
reference.

Step E5 (design 5.3) bridges the two script spaces. `script_extensions()` returns
`qor::unicode::script` (ISO 15924 tags); the break engine consumes uint8
`TS_script` ids packed as `(count, offset)` (`count = ext & 0x1f`, `offset = ext >>
5`; `count == 1` packs the id in the offset, `count >= 2` indexes a sorted run in
`TSScriptExtensions`). A sorted 178-entry `TSScriptIdentities` table maps each qor
script tag to its `TS_script` index and is binary-searched; single-script codepoints
pack directly, multi-script codepoints map, sort, and locate the matching run.
Generated and verified by `ucd_e5_analysis.cpp` (UCD 18.0.0): 178 entries, 0 gaps,
and 1114110/1114112 codepoints reproduce the retired table exactly. The only two
divergences are U+10FFFE and U+10FFFF — noncharacters above the retired table's
0x10FFFD data range — which carry no script in real text and do not affect script
breaking. `TS_script`, `TS_script_tag` and `TS_ScriptTagToScript` stay: the
OpenType tag space is font-domain vocabulary qor_unicode does not carry, and the
`'kana'`/`'hani'` collapses live in that tag space, not in this mapping.

The remaining tables are bucket B2 — not exactly reproducible from qor_unicode —
and stay as shaping-local data (sweep `ucd_sweep.cpp` and the recoverability
analyses `ucd_gap_analysis.cpp` / `ucd_e4_analysis.cpp`, reports under
`test/data/`): decomposition (plus `TSUnicodeParentDeltas`) diverges in both
directions and its DO_NOT_RECURSE pack bits have no qor_unicode counterpart;
WordBreakClass, LineBreakClass and BidirectionalClass carry KBTS subdivisions
(Extended_Pictographic split; nea/ea, IDpe, ALpe, DOTTED_CIRCLE; NI-for-range-
interior/unassigned/CJK) that are not recoverable; Flags is exact for bits 1/5/6
but diverges at bit0 for three Arabic codepoints and four bits have no UCD
property; SyllabicInfo and GraphemeBreakClass are not consistent functions of the
UCD Indic/GCB properties plus script; ParentInfo and UseClass have no qor_unicode
counterpart. The pack/unpack helpers (`TSGetDecompositionSize`,
`TSGetSyllabicClass`, `TSGetSyllabicPosition`, `TSGetParentInfoCount`,
`TSGetParentInfoDeltas`, `TSScriptExtensionCount`, `TSScriptExtensionOffset`) and
the two `QOR_PP_TS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE*` macros stay in the
header (engine/shaping_ops.h reads the macros).

Segmentation-table split (22 Dec 2026, qor_text_plan_3 D-1): the segmentation tables and
their accessors (word/line/grapheme break class, bidi class, flags, script extension,
mirror codepoint, the script-extension pool and the count/offset helpers) moved to
`segment/tables.{h,cpp}` (qor_textsegment), exported with
`qor_pp_module_interface(QOR_TEXTSEGMENT)`. ucd/tables.h keeps the residual shaping-local
tables (decomposition and parent deltas, syllabic info, joining/combining class, parent
info, use class) and re-exports the moved accessors with using-declarations, so shaping
call sites resolve them unchanged; shaping links qor_textsegment to import them. The
reference tools link qor_textsegment, include both tables.h headers and compile this
residual TU statically; they never compile segment/tables.cpp, which would clash with the
imported definitions.

The residual symbols are internal to the module, not part of qor_textshaping's exported
interface (plan Step F); the moved accessors are exported from qor_textsegment, not from
here. Step E shrank this TU from 842 KB to the B2 tables plus the adapter and the
script-identity mapping; the segmentation split reduces it further to the residual set.