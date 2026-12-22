# tables contract

The segmentation tables subsystem (qor_text_plan_3 §2.3), split from qor_textshaping's
ucd/tables. tables.cpp holds the segmentation tables and their `TSGetUnicode*` accessors
over a file-static `qor::unicode::UCDFunctions TSUnicodeUCD` instance; tables.h declares
the exported accessors. The residual shaping-local tables (decomposition and parent
deltas, syllabic info, joining/combining class, parent info, use class) stay in shaping's
ucd/tables and are re-exported there for shaping call sites.

Exported accessors (marked `qor_pp_module_interface(QOR_TEXTSEGMENT)`):

- **Break-class and property accessors** — `TSGetUnicodeWordBreakClass`,
  `TSGetUnicodeLineBreakClass`, `TSGetUnicodeGraphemeBreakClass`,
  `TSGetUnicodeSentenceBreakClass`, `TSGetUnicodeBidirectionalClass`, `TSGetUnicodeFlags`,
  `TSGetUnicodeScriptExtension`, `TSGetUnicodeMirrorCodepoint`.
  `TSGetUnicodeSentenceBreakClass` (A14, qor_text_plan_6) derives from
  `TSUnicodeUCD.property(Codepoint, unicode_property_t::SENTENCE_BREAK)` — qor_unicode's
  `ucd_sb` — and returns the class ordinal directly; no new packed table is needed, and
  out-of-range codepoints resolve to `Other` via the UCD default.
- **Script-extension pool helpers** — `TSScriptExtensionCount`, `TSScriptExtensionOffset`.
- **`TSGetScriptExtensions`** — the cross-DLL bridge to the multi-script run pool. A
  dllimport data array is not reachable through a using re-export (MSVC emits a plain,
  non-`__imp_` reference that fails to link against the import library), so consumers
  call this accessor to reach `TSScriptExtensions` instead of referencing the array.

Contract: the accessors are the cross-DLL surface and keep their signatures from the
shaping original, so call sites are unchanged. They derive from qor_unicode where the
data is raw UCD or exactly derivable, and stay as module-local tables where it is not;
the bucket-B2 tables that are not reproducible from qor_unicode remain in shaping's
residual tables. The reference tools (ucd_sweep, ucd_gap_analysis, ucd_e4_analysis,
ucd_e5_analysis) link this module and import these accessors while compiling shaping's
residual ucd/tables.cpp statically; they never compile segment/tables.cpp, which would
clash with the imported definitions.