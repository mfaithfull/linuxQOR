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

- Links `qor_module qor_host qor_reporting qor_current qor_textsegment qor_unicode`
  (shaping/CMakeLists.txt). Nothing links back into essentials/text, and qor_textshaping
  must never link qor_text (Step F design R4).
- Decomposed into subsystem folders core/, ucd/, font/, engine/, codec/ plus
  interface/ (the segment/ folder was carved out into qor_textsegment, 22 Dec 2026); every
  extracted header has a .cpp beside it, and each folder has a purpose.md.
- Exported surface: the six category classes in interface/ (ShapeContext, ShapeConfig,
  ShapeFont, ShapeGlyphs, ShapeDirect, ShapeOther), each marked
  qor_pp_module_interface(QOR_TEXTSHAPING); ShapeBreaking moved to qor_textsegment. api.h
  stays the module-internal entry-point surface — but shaping now imports qor_textsegment's
  exported TS_* functions (break engine, guesser, table accessors) via segment/api.h.
- UCD seam: ucd/tables.cpp is an adapter over qor::unicode::UCDFunctions (UCD 18.0.0). The
  bucket-A accessors (combining class, joining type, mirroring, script extension,
  decomposition) derive from qor_unicode; the KBTS-specific bucket-B2 tables (word/line/
  grapheme break, flags, syllabic info, bidi class, USE class, parent info) are kept as
  shaping-local data because they are not recoverable from qor_unicode.
- Segmentation is owned by qor_textsegment (carved out 22 Dec 2026, qor_text_plan_3 D-1,
  accepted 21 Dec 2026, docs/qor_text_opportunities.md): grapheme (UAX #29 GCB), word
  (UAX #29 WB) and line (UAX #14 + Japanese kinsoku) break engines, the grapheme/syllabic
  classification machines, the text-property guesser and the segmentation tables.
  qor_textshaping links qor_textsegment and imports the break engine; qor_text links
  qor_textsegment as the String-level segmentation seam (Group A features land on it).

## Tests

Eight test files under test/text/ exercise the interface surface (ShapeBreaking now via
qor_textsegment) plus the drift suite (test_shape_goldens.cpp) that drives ShapeContext over
every case in test/data/goldens/corpus.tsv (34 cases, 12 fonts) and compares the run/glyph
output byte-for-byte against the committed goldens. A mismatch is a derivation bug to fix,
never a baseline to move. The full QORTest run is 979/979 with exit code 0.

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