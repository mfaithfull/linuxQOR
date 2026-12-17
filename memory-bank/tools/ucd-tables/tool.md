---
Type: Tool
Scripts:
  - File: tools/ucd-tables/gen_ucd_tables.py
    Usage: "python gen_ucd_tables.py --ucd-dir <dir> --scripts-h <scripts.h> --property-h <unicodeproperty.h> --out <out.hh> — all required, no defaults; or --print-enum to emit the unicode_property_t enum body"
    Output: "writes the generated C++ header to --out; prints UCD version, script-enum count, Phase 2 property counts, Script_Extensions set/entry counts, NFKC case-fold fold/codepoint counts, CaseFolding common/full/simple/Turkic fold counts and max fold length, SpecialCasing row/candidate/sequence/condition-tag counts and max mapping length, StandardizedVariants sequence and shaping-environment counts, collation listed-codepoint/contraction/distinct-CE-list/CE/implicitweights-line counts (UCA version, max contraction length, variable-CE and fourth-weight counts), simple-case upper/lower/title mapping counts, decomposition array counts, and any UCD Script values missing from the enum to stdout"
---

# ucd-tables

## What it does

Turns the raw Unicode Character Database `.txt` files into the C++ data
tables and O(1) lookup accessors that back `qor::unicode`'s code-point
property queries. Phase 1 covers General_Category, Script, Canonical
Combining Class, Bidi_Mirroring_Glyph, East_Asian_Width, and the canonical
decomposition mapping (compose/decompose). Phase 2 covers 20 enumerated
properties (bc, blk, lb, gcb, sb, wb, hst, jt, jg, InSC, InPC, vo, age,
Numeric_Type, InCB, ea, and the four Normalization Quick Check properties
NFC_QC/NFD_QC/NFKC_QC/NFKD_QC) with @missing defaults and PropertyValueAliases
short/long normalisation, plus 59 binary properties from PropList.txt,
DerivedCoreProperties.txt and DerivedNormalizationProps.txt
(Full_Composition_Exclusion, Changes_When_NFKC_Casefolded); it emits
per-property name tables, the `ucd_property` / `ucd_property_value_name`
dispatch, and `ucd_enum_value_count` (each enumerated property's value count
derived from its name table). Script_Extensions is
generated separately from ScriptExtensions.txt as per-codepoint set ordinals
over contiguous script lists (`ucd_scx`, `ucd_scx_flat`, `ucd_scx_start`,
`ucd_scx_count`), exposed via `IUnicodeFunctions::script_extensions` (a
`std::span`), not through the property query. NFKC_CF / NFKC_SCF are
generated separately from DerivedNormalizationProps.txt as per-codepoint fold
sequences (flat sequence array + per-cp starts/counts, identity default = the
codepoint, empty fold = removed), exposed via the `nfkc_case_fold` /
`nfkc_simple_case_fold` out-param methods. CaseFolding.txt is generated as
four status tables — common (C), full (F), simple (S) and Turkic (T) — each a
per-codepoint fold-sequence ordinal over a deduplicated flat array
(`ucd_cf_common`/`ucd_cf_full`/`ucd_cf_simple`/`ucd_cf_turkic` + flat/start/
count), exposed via the `case_fold` out-param method with a `case_fold_mode_t`
selector (simple = C+S, full = C+F, Turkic variants replace the normal mapping
for U+0049/U+0130). SpecialCasing.txt is generated as per-codepoint
candidate blocks over a flat candidate array (`ucd_special_casing` packtab
ordinal + `ucd_spcl_block_start`/`ucd_spcl_block_count` + `ucd_spcl_cand`,
`ucd_spcl_seq_flat`, `ucd_spcl_cond_flat`): each row contributes one candidate
per direction (LOWER/TITLE/UPPER) carrying its condition tags (BCP 47 language
tags tr/az/lt and casing contexts Final_Sigma/After_I/More_Above/
After_Soft_Dotted/Not_Before_Dot; an empty mapping sequence means the code
 point is removed in that direction), exposed via `IUnicodeFunctions::
 special_casing` (a `std::span` of `special_casing_mapping_t`, C++-only).
StandardizedVariants.txt is generated as a sorted (base << 32) | selector
uint64 key array (`ucd_sv_keys`) plus pre-built appearance rows
(`ucd_sv_rows`: description string_view + shaping-environment span over
`ucd_sv_env_flat`; an empty span means no environment restriction), exposed
via `IUnicodeFunctions::standardized_variant` (a
`std::optional<standardized_variant_t>`, C++-only). Ideographic (UTS #37)
and emoji (UTS #51) variation sequences are deliberately excluded.
allkeys.txt (DUCET, UCA 18.0.0) is generated as collation weight data: a
deduplicated flat collation-element array plus sparse sorted per-codepoint
keys with CE-list ordinals (behind `UCDFunctions::collation_elements`), a
separate contraction table for multi-codepoint charLists (behind
`collation_contraction`), and the `@implicitweights` siniform-ideographic
ranges and lead units; Hangul syllables are absent and derive at runtime.
The `*` variable marker and any fourth weight are parsed but not emitted
(the root exposes three levels at Non-ignorable variable weighting).
Simple case mappings (UnicodeData.txt fields 12-14) are
packed per direction (upper/lower/title) with a CASE_UNMAPPED sentinel,
exposed via `simple_case`. Enumerated properties
are packed with `packTab`; the decomposition mapping uses the HarfBuzz
encode3 scheme. The output is a single generated header (`ucdtables_gen.hh`)
meant to be `#include`d by exactly one `qor_unicode` translation unit so
downstream TUs link `qor_unicode` instead of inlining the data; the test TU
additionally includes it to read `ucd_enum_value_count`.

## Contract

Required arguments (none may default, per TOOL-FORMAT):

- `--ucd-dir` — directory holding the raw UCD `.txt` files (e.g.
  `src/qor/essentials/text/unicode/ucd`).
- `--scripts-h` — the hand-written script enum header (`scripts.h`); the
  generator reads it to map UCD script values onto enum ordinals and reports
  any UCD Script value the enum does not carry.
- `--property-h` — the hand-written `unicode_property_t` enum header
  (`unicodeproperty.h`); the generator validates the enum against the
  generated property set (unknown entry = error, unlisted property =
  warning). `--print-enum` re-emits the enum body instead of generating.
- `--out` — the generated C++ header to write (overwritten wholesale; it is
  never hand-edited).

Resolved paths the run writes: only `--out`. Nothing else is written; the
report goes to stdout.

Dependency: `pip install packtab` (1.9.0 used). The script exits `1` with a
`MISSING dependency` message if packtab is absent.

Exit codes: `0` clean; `2` when one or more UCD Script values are missing
from `--scripts-h` (the header is still written, but the enum must be
updated and the tool re-run); `1` on a missing dependency or a parse error.

## Provenance

Ported from HarfBuzz `src/gen-ucd-table.py` plus the `packTab` package, but
rewritten to read the raw UCD `.txt` files directly (HarfBuzz reads
`ucd.nounihan.grouped.xml`) and to emit a single self-contained qor header.

Bugs fixed relative to the HarfBuzz original / first draft:

- The decomposition `dm2` u32/u64 split originally relied on the raw
  `(a,b,adjustment)` sort happening to place every u32-class entry before
  every u64-class one, and asserted contiguity by comparing mismatched
  types (keys vs. `(key, targets)` pairs), so it always fired. Replaced with
  an explicit partition whose ordinals are assigned over `[u32 then u64]`,
  which stays consistent with `UCDFunctions::decompose`'s index arithmetic
  regardless of sort interleaving, while each array remains sorted by `(a,b)`
  for `compose`'s binary search.
- The `encode3_11_7_14` helper was mis-transcribed (unbalanced parentheses)
  and the `decode3_*` helpers were missing; both now match `ucdtable.h`
  verbatim so the generated header is self-contained and compiles.

Validated against the in-tree Unicode-15-era `ucdtable.h`: decomposition
array counts match exactly (dm1_p0=825, dm1_p2=110, dm2_u32=638,
dm2_u64=408), and a runtime round-trip of compose/decompose over both the
32-bit and 64-bit paths plus script/general-category lookups passes.