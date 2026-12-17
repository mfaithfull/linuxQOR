# UCDFunctions contract

`UCDFunctions` implements `IUnicodeFunctions` from the generated UCD
tables in `ucdtables_gen.hh`, produced by `tools/ucd-tables/gen_ucd_tables.py`
from the Unicode Character Database (UCD 18.0.0). It is the table-backed
property provider of the unicode module. `ucdfunctions.h` declares the class
and the Hangul helpers; `ucdfunctions.cpp` defines the table-backed lookups.

## What it guarantees

- `general_category` is the table's gc value cast to
  `general_category_t`; `script` is the script map entry at the
  table's script index; `mirroring` adds the table's signed mirroring
  delta to the codepoint, so a codepoint with no mirroring maps to
  itself.
- `combining_class` is the table's canonical combining class cast to
  `combining_class_t`. `eastasian_width` maps the table's
  East_Asian_Width ordinal (0=N 1=Na 2=W 3=F 4=A 5=H) to a cell width:
  Wide (W) and Fullwidth (F) report 2, every other category reports 1.
- `compose` handles Hangul syllable composition algorithmically using
  the standard Unicode LV/LVT constants, and otherwise looks up the
  precomposed codepoint whose canonical decomposition is the given
  (base, mark) pair. The compact 32-bit table covers bases below
  U+0800 paired with marks in the combining diacritical marks block
  (U+0300..U+037F); all other pairs use the full 64-bit table. It
  returns false, with output 0, when there is no such composition.
- `decompose` handles Hangul algorithmically and otherwise walks the
  table's decomposition indices: single-codepoint decompositions first
  (plane 0, then plane 2), then two-codepoint decompositions in the
  compact and full encodings. It returns false when the codepoint has
  no decomposition.
- `decompose_compatibility` looks up the codepoint in the generated sparse
  compatibility decomposition table (`ucd_cd_keys`/`ucd_cd_start`/`ucd_cd_count`/
  `ucd_cd_flat`): a binary search over the ascending codepoint keys locates
  the codepoint, and the start/count arrays give the offset and length of the
  decomposition sequence in the flat array. The function returns the count of
  codepoints written to the caller's buffer, or 0 when the codepoint has no
  compatibility decomposition. The maximum sequence length is 18 codepoints
  in UCD 18.0; the caller's buffer must hold that many codepoints.
  Out-of-range codepoints return 0 with no read outside the table.
- `property` dispatches to the generated per-codepoint accessor for the
  requested `unicode_property_t`: enumerated properties (bc, blk, lb,
  gcb, sb, wb, hst, jt, jg, InSC, InPC, InCB, vo, age, numeric type) return a
  value ordinal, binary properties return 0 or 1. `property_value_name`
  resolves an enumerated ordinal to its canonical UCD short name from
  the generated name tables, and returns `nullptr` for binary
  properties and out-of-range values.
- `script_extensions` returns a `std::span<const script>` over the
  generated Script_Extensions tables: `ucd_scx(cp)` gives a set ordinal
  indexing contiguous script lists in `ucd_scx_flat` via
  `ucd_scx_start`/`ucd_scx_count`; a codepoint sentinel (`ucd_scx_unlisted`)
  means single-script, so the span synthesises its one Script value from
  `ucd_sc_map`. The span never owns the data.
- `numeric_value` returns a `std::optional<numeric_value_t>` over the
  generated sparse Numeric_Value tables (`ucd_nv_keys`/`ucd_nv_num`/
  `ucd_nv_den`): a binary search over the ascending codepoint keys locates
  the codepoint, and the parallel numerator/denominator arrays give the
  exact reduced rational (denominator positive, magnitude to 10^12). A
  codepoint absent from the tables yields `std::nullopt`.
- `digit_value` returns a `std::optional<uint8_t>` — the decimal digit value
  (0-9) for a codepoint. It checks that the codepoint's General_Category is
  Nd (DECIMAL_NUMBER) and that its Numeric_Value numerator is 0-9 with
  denominator 1; otherwise it yields `std::nullopt`. Roman numerals (Nl),
  vulgar fractions (No) and other numerics carry a Numeric_Value but are
  NOT decimal digits. Out-of-range codepoints yield `std::nullopt` with no
  out-of-range table reads.
- `nfkc_case_fold` / `nfkc_simple_case_fold` copy the NFKC case-fold /
  simple case-fold sequence from the generated `ucd_nfkc_cf*` /
  `ucd_nfkc_scf*` tables into the caller's buffer and return the count.
  A shared `copy_case_fold` helper resolves a codepoint's fold via
  `starts`/`counts`/`flat`; a codepoint with no entry is the identity
  (its own codepoint, count 1) and an empty fold (U+00AD) yields count 0.
  These are the normalisation folds, not CaseFolding.txt.
- `case_fold` copies the default CaseFolding.txt fold sequence for the
  given `case_fold_mode_t` mode into the caller's buffer and returns the
  count. It consults the four generated status tables in order: the Turkic
  (T) table first when the mode is a TURKIC variant (so it replaces the
  normal mapping for U+0049 / U+0130), then the common (C) table (which
  applies in both simple and full folding), then the simple (S) or full
  (F) table depending on the mode. A codepoint with no entry in any
  consulted table is the identity (its own codepoint, count 1). The longest
  fold is 3 codepoints in UCD 18.0.
- `special_casing` returns a `std::span<const special_casing_mapping_t>`
  over the generated SpecialCasing.txt tables: `ucd_special_casing(cp)`
  gives a candidate-block ordinal indexing the flat candidate array
  (`ucd_spcl_cand`, one candidate per direction per row, each with its
  mapped sequence from `ucd_spcl_seq_flat` and condition tags from
  `ucd_spcl_cond_flat`) via `ucd_spcl_block_start` / `ucd_spcl_block_count`.
   The sentinel `ucd_special_casing_unlisted` means no row for the codepoint,
   so the span is empty (its full case is its simple mapping or identity). An
   empty mapped sequence means the codepoint is removed in that direction;
   empty conditions means the mapping is unconditional.
- `standardized_variant` returns a `std::optional<standardized_variant_t>`
  over the generated StandardizedVariants.txt tables: the (base << 32) |
  selector keys are stored sorted ascending in `ucd_sv_keys` and a binary
  search locates the pair, returning the pre-built appearance row
  `ucd_sv_rows` — the description plus the environments spanning
  `ucd_sv_env_flat` (an empty span means no environment restriction). A pair
  absent from the tables yields `std::nullopt`.
- `collation_elements`, `collation_contraction` and `implicit_weight` are the
  collation primitives consumed by the collation driver (`collation.h` /
  `collation.cpp`), and are deliberately NOT on `IUnicodeFunctions`: the
  interface is per-codepoint and exported for external implementers, so a new
  pure virtual would break them. They read the generated DUCET tables -
  `ucd_coll_keys` / `ucd_coll_ce_ord` over the deduplicated `ucd_coll_ce_flat`
  for single codepoints, `ucd_ctt_*` for the multi-codepoint contractions, and
  `ucd_iw_*` for the `@implicitweights` ranges - returning a `std::span` over
  the flat weight array (empty when the codepoint is not listed, so the driver
  derives its weights). `implicit_weight` reports the lead unit and the base of
  the smallest range sharing that lead, or zero when the codepoint is outside
  every range; the Table 16 arithmetic itself lives in the driver, so the
  derived weights are computed at runtime rather than baked into tables. The
  weights are `collation_weight_t`, declared in `func.h` alongside the other
  table-support structs so the generated header stays self-contained. All three
  are declared here and defined in `ucdfunctions.cpp`, the one translation unit
  that includes `ucdtables_gen.hh`; that is the one-TU rule the collation
  surface preserves - the generated header is never pulled into a second object
  file, so the tables exist once.
- All lookups are total over `codepoint_t`: the table accessors bound
  the input and return sentinels outside their coverage, so no lookup
  can read outside the tables.
- `UcdVersion()` is a free function returning `std::string_view` — the UCD
  version the tables were generated from. It reads the generated `ucd_version`
  constant (single source of truth, no duplicated literal). The version is a
  module-level fact, not a per-codepoint property, so it is not on
  `IUnicodeFunctions`. A UCD upgrade regenerates the constant and updates
  the test pin together.

## Current state

- Every `IUnicodeFunctions` override is defined. `decompose_compatibility`
  is implemented: it looks up the generated sparse compatibility decomposition
  table and returns the decomposition sequence (3901 entries, max length 18 in
  UCD 18.0). `normalize` is implemented for all four forms: NFD and NFC use
  canonical decomposition + canonical ordering (+ greedy recomposition for
  NFC); NFKD and NFKC use compatibility decomposition + canonical decomposition
  + canonical ordering (+ greedy recomposition for NFKC). `combining_class` and
  `eastasian_width` were the last two left commented out (D173) and are
  now table lookups against `ucdtables_gen.hh`, so `UCDFunctions` can be
  instantiated. Consuming it from another module still requires linking
  `qor_unicode` and exporting its symbols (D173 option 1).
- The Phase 2 generic property query is implemented: 79 properties
  (20 enumerated, 59 binary) are generated from DerivedAge.txt,
  EastAsianWidth.txt, PropertyValueAliases.txt, the break/vo/hst/jt/jg/
  InSC/InPC files, Blocks.txt, PropList.txt and DerivedCoreProperties.txt
  (InCB is a
  single-valued enumerated property read from DerivedCoreProperties.txt's
  three-column rows). Script_Extensions is implemented separately via
  `script_extensions` (a `std::span`, not a `unicode_property_t` entry).
  Numeric_Value is implemented separately via `numeric_value` (a
  `std::optional<numeric_value_t>` over a sparse sorted-key rational
  table, not a `unicode_property_t` entry). Normalisation is done: the
  four Quick Check properties (NFC_QC, NFD_QC, NFKC_QC, NFKD_QC) are
  enumerated (M/N/Y), Full_Composition_Exclusion and
  Changes_When_NFKC_Casefolded are binary, and NFKC_CF / NFKC_SCF are
  sequence arrays behind `nfkc_case_fold` / `nfkc_simple_case_fold`.
  Phase 3 case mappings are in progress: simple case (UnicodeData.txt
  fields 12-14) is behind `simple_case`, the raw CaseFolding.txt
  common/full/simple/Turkic status tables are behind `case_fold` with a
  mode selector, and the SpecialCasing.txt candidate mappings (locale +
  context conditions) are behind `special_casing` as the codepoint-level
  primitive. The string-level full-case scan is done as
  `qor::unicode::FullCaseMapping` (fullcase.h/.cpp), which consumes these
  primitives to apply the final-sigma / After_I / More_Above /
  After_Soft_Dotted scans over a context window with BCP 47 locale
  selection; `AbstractString::ToUpper`/`ToLower` use it. StandardizedVariants
  is behind `standardized_variant`: the pair lookup returns the appearance
  description and shaping environments for a standardised variation
  sequence. Phase 3 is complete.
  `test/text/test_unicode_functions.cpp` exercises the public interface
  against verified UCD values.
- `eastasian_width`'s cell-width mapping (W/F -> 2, else 1) is a chosen
  interpretation; the interface only promises a plausible `unsigned int`
  and no caller pins a different convention yet.

## Assumptions

- Callers pass `codepoint_t` values; there is no validation beyond the
  tables' own bounds.
- The Hangul constants are the Unicode standard syllable decomposition
  constants; changing them means regenerating against a different
  Unicode version.