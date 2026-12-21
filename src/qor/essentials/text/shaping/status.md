# qor_textshaping status

Status: the kb_text_shape.h port is complete through Step G. The module exports its API
through the seven interface classes under interface/, is deduplicated against qor_unicode,
and is covered by QORTest plus a 34-case golden drift suite.

The ported copy is a guarded transformation of the unmodified reference
(kb_text_shape.h/.c, zlib, Jimmy Lefevre, v2.34a), which still builds and against which the
golden tool still runs (D7 oracle). The KBTS_* platform macros are replaced by qor_pp_*
equivalents and standard C++ types; the implementation lives in one .cpp per extracted
header and the aggregate qor_textshaping.h is declarations-only.

## Current shape

- Links `qor_module qor_host qor_reporting qor_current qor_unicode`
  (shaping/CMakeLists.txt). Nothing links back into essentials/text, and qor_textshaping
  must never link qor_text (Step F design R4).
- Decomposed into subsystem folders core/, ucd/, segment/, font/, engine/, codec/ plus
  interface/ (rule of 7); every extracted header has a .cpp beside it, and each folder has a
  purpose.md.
- Exported surface: the seven category classes in interface/ (ShapeContext, ShapeConfig,
  ShapeFont, ShapeGlyphs, ShapeDirect, ShapeBreaking, ShapeOther), each marked
  qor_pp_module_interface(QOR_TEXTSHAPING). api.h stays the module-internal entry-point
  surface, so no free TS_* function is reachable from outside the module.
- UCD seam: ucd/tables.cpp is an adapter over qor::unicode::UCDFunctions (UCD 18.0.0). The
  bucket-A accessors (combining class, joining type, mirroring, script extension,
  decomposition) derive from qor_unicode; the KBTS-specific bucket-B2 tables (word/line/
  grapheme break, flags, syllabic info, bidi class, USE class, parent info) are kept as
  shaping-local data because they are not recoverable from qor_unicode.
- Segmentation is owned entirely by this module (Shaping_StepE_design.md section 5.5):
  grapheme (UAX #29 GCB), word (UAX #29 WB) and line (UAX #14 + Japanese kinsoku) break
  engines, plus run-direction detection. Accepted 21 Dec 2026
  (docs/qor_text_opportunities.md D-1): segment/ will be carved into a new qor_textsegment
  module that qor_textshaping links and that qor_text links instead of qor_textshaping. Not
  yet done.

## Tests

Eight test files under test/text/ exercise the seven interface classes through their public
surface only, plus the drift suite (test_shape_goldens.cpp) that drives ShapeContext over
every case in test/data/goldens/corpus.tsv (34 cases, 12 fonts) and compares the run/glyph
output byte-for-byte against the committed goldens. A mismatch is a derivation bug to fix,
never a baseline to move. The shaping subset is 50/50 green; the full QORTest run is
955/955 with exit code 0.

## Open items

- Non-QOR allocation (D4): 30 `// D4:` markers remain across 13 files (core/allocator.cpp,
  engine/*, font/lifecycle.cpp). Every context, arena, config and scratchpad created without
  a caller-supplied allocator routes through TSDefaultAllocator, whose only heap calls are
  `new[]`/`delete[]` at core/allocator.cpp:59,64. The KBTS_MALLOC/KBTS_FREE macros exist only
  in the unmodified reference, not in the port. Revisit the QOR-allocation and error-system
  decisions once the complexity is visible (plan D4).
- Known build noise: the vendored code under the project's /W4 Debug policy emits advisory
  warnings — C4366 (unaligned field address, inherent to the original's unaligned TTF reads),
  C4505/C4100 (unused static helpers and parameters in the original), and one C4996 (fopen
  deprecation) from the stdio font load, which stays stdio-based until the D6 decision.
- Test gaps worth closing before the Group A work lands (docs/qor_text_opportunities.md
  section 6): the breaking tests assert only BreakCount bounds, with no assertion on break
  flags, script or direction; no threading tests; no CJK/Greek/Cyrillic coverage;
  CollationTest.zip / NormalizationTest.txt absent (B4); no test_decimal.cpp; no
  string-surface tests for collation or ParseDecimal.