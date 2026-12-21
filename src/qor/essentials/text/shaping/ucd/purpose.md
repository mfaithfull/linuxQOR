qor_textshaping UCD subsystem.

The Unicode Character Database seam: ucd/tables.cpp is an adapter over
qor::unicode::UCDFunctions (UCD 18.0.0). The TSGetUnicode* accessors keep their
signatures, but their bodies cross into qor_unicode for the bucket-A properties
(combining class, joining type, mirroring, script extension, decomposition). The
KBTS-specific bucket-B2 tables (word/line/grapheme break classes, flags,
syllabic info, bidi class, USE class, parent info) are kept as shaping-local data
because they are not recoverable from qor_unicode. Reference-only analysis tools
(ucd_sweep, ucd_gap_analysis, ucd_e4_analysis, ucd_e5_analysis) sit alongside and
are never linked into the shipped module. Internal to the module, not part of the
exported interface.