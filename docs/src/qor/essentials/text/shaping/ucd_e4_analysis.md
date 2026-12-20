# qor_textshaping UCD E4 recoverability analysis

Step E4 reference-only companion to the equivalence sweep
(Shaping_StepE_design.md sections 7 and 9). The E1 sweep classified the four
bucket-B1 tables (decomposition, flags, syllabic info, grapheme break class) as
"rule recovery needed" but did not decide recoverability. This tool decides, per
table, whether the KBTS table is an exact function of the data `qor::unicode`
exposes, over the full codepoint range 0x0..0x10FFFF. A table that is not an exact
function cannot be substituted; per the design it is reclassified B2 and kept as
shaping-local data.

## Contract

- Reference-only: never linked into the shipped `qor_textshaping`. It compiles the
  ported table TU itself, because the ported copy exports nothing (same as the
  sweep and the gap analysis).
- Per-table tests:
  - **Decomposition** — the KBTS pack against `decompose()` (canonical), in both
    directions, plus the DO_NOT_RECURSE flag usage. The reverse direction excludes
    Hangul syllables, which qor_unicode handles algorithmically and which are
    absent from KBTS's UnicodeData.txt field-5 table. `decompose()` exposes only
    the codepoint pair, not the pack's DO_NOT_RECURSE bits, so those are reported
    as KBTS-side data with no qor_unicode counterpart.
  - **Flags** — each candidate-derivable bit (MODIFIER_COMBINING_MARK,
    DEFAULT_IGNORABLE, DECIMAL_DIGIT, NON_SPACING_MARK) against its UCD property;
    the four rule-recovery bits (OPEN_BRACKET, CLOSE_BRACKET, PART_OF_WORD,
    RECOMPOSITION_RHS) have no binary UCD property and are reported as such.
  - **SyllabicInfo** — whether the (class, position) pack is a consistent function
    of (INDIC_SYLLABIC_CATEGORY, INDIC_POSITIONAL_CATEGORY), and of that plus
    script; any key mapping to more than one KBTS value is a rule gap.
  - **GraphemeBreakClass** — whether the KBTS class is a consistent function of
    (GRAPHENE_CLUSTER_BREAK, INDIC_SYLLABIC_CATEGORY), and of that plus script.
- Bit comparisons use `(flags >> bit) & 1`, so a set bit compares equal to a true
    candidate. (The E1 sweep's flags section compared `(flags & N)` against a
    0/1 candidate, which only ever matches when the bit is clear and understated
    the match counts for bits 1, 5 and 6; this tool supersedes those counts.)
- Output is the E4 work order and evidence, committed at
  `test/data/ucd_e4_report.txt`. The tool writes nothing.
- Outcome (recorded in `shaping/status.md`): none of the four tables is exactly
  reproducible, so all four are reclassified B2 and kept; Step E substitutes no
  B1 table.