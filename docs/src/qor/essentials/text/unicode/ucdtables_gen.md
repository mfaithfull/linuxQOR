# ucdtables_gen.hh contract

The generated data header carrying the Unicode Character Database tables
that back `qor::unicode`'s codepoint property queries, plus the O(1)
accessors over them. Produced by `tools/ucd-tables/gen_ucd_tables.py` from
the raw UCD `.txt` files; source UCD 18.0.0.

Within `qor_unicode` the header is included by exactly one translation
unit (`ucdfunctions.cpp`), so downstream TUs link `qor_unicode` instead of
inlining the data. The test TU (`test/text/test_unicode_functions.cpp`)
additionally includes it to read `ucd_enum_value_count`.

## Table families

Counts are reported on the generator's stdout at each run and are not
pinned here: the table set grows with the UCD version and the property
set.

- General category, script, canonical combining class, bidi mirroring and
  East Asian width — one packed accessor per property.
- Canonical decomposition mapping: the encode3/decode3 packing helpers and
  the dm1/dm2 decomposition maps behind `compose` / `decompose`.
  Compatibility decompositions are generated as well: a sparse sorted-key
  table over a deduplicated flat sequence array (UnicodeData.txt field 5,
  for entries whose field 5 starts with '<'), backing `decompose_compatibility`;
  Hangul syllables are excluded (handled algorithmically).
- Enumerated properties (bidi class, block, line break, graphene cluster
  break, sentence break, word break, joining type and group, Indic
  syllabic and positional categories, vertical orientation, age, numeric
  type, Indic conjunct break, East Asian width, and the four normalization
  quick checks) and binary properties from PropList.txt,
  DerivedCoreProperties.txt and DerivedNormalizationProps.txt, packed with
  packtab, with per-property name tables and the `ucd_property` /
  `ucd_property_value_name` dispatch. `ucd_enum_value_count` carries each
  enumerated property's value count, derived from its name table, so tests
  round-trip the full value sets without hand-copying counts.
- Numeric value keys (UnicodeData.txt field 8) behind `numeric_value`.
- Script extensions: per-codepoint set ordinals over contiguous script
  lists (flat array plus per-codepoint starts/counts); single-script
  codepoints are marked unlisted and resolve to their Script value.
- NFKC case folds and NFKC simple case folds: per-codepoint fold sequences
  over flat arrays; unlisted means identity, a zero count means the code
  point folds to the empty string.
- Case folding: common, full, simple and Turkic status tables from
  CaseFolding.txt, each a per-codepoint fold-sequence ordinal over a
  deduplicated flat array; unlisted means identity.
- Special casing: per-codepoint candidate blocks over a flat candidate
  array, one candidate per direction (LOWER/TITLE/UPPER) carrying its
  condition tags; an empty mapped sequence means the codepoint is removed
  in that direction.
- Standardized variants: sorted `(base << 32) | selector` key array plus
  pre-built appearance rows (description string plus shaping-environment
  span; an empty span means no environment restriction). Ideographic and
  emoji variation sequences are deliberately excluded.
- Collation weights (allkeys.txt, DUCET, UCA 18.0.0): a deduplicated flat
  collation-element array (`ucd_coll_ce_flat`, each element a
  primary/secondary/tertiary triple) plus a sparse sorted per-codepoint key
  array with CE-list ordinals (behind `collation_elements`), a separate
  contraction table for multi-codepoint charLists (behind
  `collation_contraction`), and the `@implicitweights` siniform-ideographic
  ranges and lead units. Hangul syllables are absent from the DUCET and
  derive at runtime. The `*` variable marker and any fourth weight are
  parsed but not emitted: the root exposes three levels at Non-ignorable
  variable weighting, where neither alters the L1-L3 weights.
- Simple case mappings (upper/lower/title), packed per direction.

## Regeneration

Run from the workspace root:

    python tools/ucd-tables/gen_ucd_tables.py --ucd-dir src/qor/essentials/text/unicode/ucd --scripts-h src/qor/essentials/text/unicode/scripts.h --property-h src/qor/essentials/text/unicode/unicodeproperty.h --out src/qor/essentials/text/unicode/ucdtables_gen.hh

All arguments are required; none default. `--print-enum` re-emits the
`unicode_property_t` enum body instead of generating, so the hand-written
enum can be kept in step. The generator depends on the `packtab` package
(`pip install packtab`); without it the run exits 1 with a MISSING
dependency message. Exit codes: 0 clean; 2 when a UCD Script value is
missing from the script enum (the header is still written, but the enum
must be updated and the tool re-run); 1 on a missing dependency or a parse
error. Only `--out` is written; the report goes to stdout.

## GENERATED FILE

Never hand-edit this header. Every change belongs in the generator or in
the raw UCD files, followed by a regeneration run; the file is overwritten
wholesale on each run.

## Invariants

- Totality with per-accessor bounds and sentinels: every accessor accepts
  any `uint32_t` and bounds-checks the input against the highest codepoint
  its table covers, returning a per-table sentinel for out-of-range input.
  Nothing traps or asserts; an out-of-range input always yields the
  sentinel.
- CASE_UNMAPPED: the simple-case tables use the sentinel 0x110000 (Unicode
  repertoire size, one past the last codepoint) for "no mapping in this
  direction"; consumers translate it to the identity mapping.
- Enum validation: the generator validates the hand-written
  `unicode_property_t` enum against the generated property set on every
  run — an enum entry with no generated table is an error, and a generated
  property missing from the enum is a warning. Ordinals are table-internal
  (see `unicodeproperty.md`), so the enum order follows `--print-enum`.