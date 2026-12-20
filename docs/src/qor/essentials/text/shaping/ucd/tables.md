# ucd/tables contract

The Unicode tables subsystem, extracted verbatim from qor_textshaping.h (plan
Step C). The paged UCD property tables and the accessors that read them:
decomposition, word break, line break, grapheme break, syllabic info, flags,
bidirectional class, joining type, combining class, parent info, USE class,
script extension and mirroring, plus the pack/unpack helpers
(`kbts__GetDecompositionSize`, `kbts__GetSyllabicClass`,
`kbts__GetParentInfoCount`, `kbts__ScriptExtensionCount`,
`kbts__ScriptExtensionOffset`). Per plan Step D the table definitions and
accessor bodies live in `ucd/tables.cpp` as external-linkage symbols; the header
carries the matching `extern` table declarations and function declarations. The
two `KBTS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE*` macros stay in the header,
since engine/shaping_ops.h reads them.

These tables parallel data qor_unicode already ships (scripts.h,
combiningclass.h, codepoint.h, generalcategory.h and the script data); plan
Step E decides enum substitution vs table dedup vs both, after verifying the
transitive link closure is cycle-free. Every symbol is internal to the module,
not part of the exported interface (plan Step F). The block is a guarded
transformation of the original (plan D7); it is included at its extraction point
in qor_textshaping.h and must keep compiling.