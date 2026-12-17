# func.h contract

`func.h` defines the unicode property interface (`IUnicodeFunctions`)
and the C-style dispatch structure (`unicode_funcs_t`) derived from
HarfBuzz's unicode function table, plus the static codepoint helpers
built on them.

## Interface

- `IUnicodeFunctions` declares the per-codepoint property API:
  combining class, East Asian width, general category, mirroring,
  script, canonical compose/decompose, compatibility decomposition,
  and the generic Phase 2 property query — `property` returns a value
  ordinal for enumerated properties (0/1 for binary ones, keyed on
  `unicode_property_t` from `unicodeproperty.h`) and
  `property_value_name` resolves an enumerated ordinal to its UCD
  value name. Its pure virtuals are declared in the class's private
  section — an oversight rather than a contract (see findings);
  implementations override them regardless.
- `script_extensions` returns `std::span<const script>` — the set of
  scripts a codepoint is commonly used in. A codepoint absent from
  ScriptExtensions.txt is single-script, so the span holds its single
  Script value; the span views static table data and never owns it.
  This is C++-only: a `std::span` cannot live in the C function-pointer
  table, so `unicode_funcs_t` deliberately has no entry for it.
- `numeric_value` returns `std::optional<numeric_value_t>` — the Unicode
  Numeric_Value (UnicodeData.txt field 8) as an exact rational. The
  struct is `numeric_value_t { int64_t numerator; int64_t denominator; }`,
  reduced by gcd with a positive denominator (plain integers get
  denominator 1); the magnitude reaches 10^12, so int64 is required and a
  scaled/fixed-point encoding would not be exact. A codepoint with no
  Numeric_Value yields `std::nullopt`. Like `script_extensions`, this is
  C++-only: `std::optional` cannot live in the C function-pointer table,
  so `unicode_funcs_t` deliberately has no entry for it.
- `nfkc_case_fold` and `nfkc_simple_case_fold` return the NFKC case-fold
  and simple case-fold sequences from DerivedNormalizationProps.txt
  (`NFKC_CF` / `NFKC_SCF`). Both take a caller-supplied `codepoint_t*`
  out buffer and return the number of codepoints written, mirroring
  `decompose_compatibility`'s C-style shape, so they have `unicode_funcs_t`
  entries. A codepoint with no fold entry is the identity (returns its own
  codepoint, length 1); a codepoint whose fold is the empty string (e.g.
  U+00AD SOFT HYPHEN, UAX #44 §4.2.11) returns length 0. The longest fold
  is 18 codepoints (U+FDFA), so callers should provide at least 18 slots.
  These are the normalisation-based folds, not the raw CaseFolding.txt
  data (see `case_fold` below).
- `simple_case` returns the simple uppercase/lowercase/titlecase mapping
  (UnicodeData.txt fields 12-14) for a codepoint in the given
  `case_direction_t` (UPPER / LOWER / TITLE). A codepoint with no mapping
  in that direction maps to itself. Single-codepoint in/out, so it has a
  `unicode_funcs_t` entry.
- `case_fold` returns the default case-fold sequence from CaseFolding.txt
  in the given `case_fold_mode_t` mode: SIMPLE applies the common + simple
  mappings, FULL the common + full mappings (strings may grow), and the
  TURKIC_SIMPLE / TURKIC_FULL variants additionally apply the Turkic
  replacement for uppercase I and dotted I (tr/az locales). It takes a
  caller-supplied `codepoint_t*` out buffer and returns the number of
  codepoints written; a codepoint with no recorded folding is the identity
  (length 1). The longest fold is 3 codepoints in UCD 18.0. It has a
  `unicode_funcs_t` entry. These are the raw CaseFolding.txt folds,
  distinct from the normalisation-based NFKC folds above.
- `special_casing` returns the SpecialCasing.txt candidate mappings for a
  codepoint as `std::span<const special_casing_mapping_t>`: one candidate
  per direction (LOWER / TITLE / UPPER) per row, each carrying the row's
  condition tags. `special_casing_mapping_t` is
  `{ case_direction_t direction; std::span<const codepoint_t> mapped;
  std::span<const std::string_view> conditions; }` — an empty `mapped`
  sequence means the codepoint is removed in that direction, and empty
  `conditions` means the mapping is unconditional. Conditions are BCP 47
  language tags (`tr` / `az` / `lt`) and casing contexts (`Final_Sigma`,
  `After_I`, `More_Above`, `After_Soft_Dotted`, `Not_Before_Dot`), spelled
  as in the UCD file (case distinctions are not significant). A codepoint
  absent from SpecialCasing.txt yields an empty span (its full case is its
  simple mapping or identity); the span views static table data and never
  owns it. This is the codepoint-level primitive for full case: the
  string-level full-case code selects candidates by direction and applies
  the locale / context conditions (final-sigma, After_I, More_Above,
  After_Soft_Dotted scans) using the Cased / Case_Ignorable property
  queries. Like `script_extensions` and `numeric_value`, this is C++-only:
  spans and string_views cannot live in the C function-pointer table, so
  `unicode_funcs_t` deliberately has no entry for it.
- `standardized_variant` returns `std::optional<standardized_variant_t>`
  for the base + variation-selector pair: `standardized_variant_t` is
  `{ std::string_view description; std::span<const shaping_environment_t>
  environments; }`, where `shaping_environment_t` is ISOLATE / INITIAL /
  MEDIAL / FINAL (the StandardizedVariants.txt field 2 positions). An
  empty environments span means the file records no environment
  restriction. A pair that is not a standardised variation sequence yields
  `std::nullopt`. Ideographic (UTS #37) and emoji (UTS #51) variation
  sequences are not in StandardizedVariants.txt and are not covered. Like
  `script_extensions` and `special_casing`, this is C++-only: spans and
  string_views cannot live in the C function-pointer table, so
  `unicode_funcs_t` deliberately has no entry for it.
- `unicode_funcs_t` mirrors HarfBuzz's function-table shape: a parent
  pointer, a table of function pointers with per-function user data and
  destroy hooks, now including the two generic property entries, the two
  NFKC case-fold entries, `simple_case` and `case_fold`. The
  member wrappers forward to the table, so any implementation adaptable
  to the table shape can be driven through this struct.

## Behaviour contracts

- `compose` treats codepoint 0 as "no composition": it never composes
  with 0 and writes 0 to the output before delegating.
- `decompose` pre-loads the identity decomposition (`a = ab`, `b = 0`)
  before delegating, so an implementation with no decomposition entry
  leaves the identity in place.
- `decompose_compatibility` normalises results: a single-codepoint
  identity result collapses to 0, and the returned count is always
  terminated with a 0 in the output array.
- `is_default_ignorable` deliberately does not hide U+115F, U+1160,
  U+3164 and U+FFA0 (the Hangul fillers), matching Uniscribe's
  regular-spacing-glyph treatment, and also ignores U+1BCA0..1BCA3.
  Its ranges follow the Unicode 14.0 Default_Ignorable_Code_Point set.
- `space_fallback_type` is an estimate of a codepoint's spacing role
  for fallback layout, not a property lookup.
- `vertical_char_for` maps selected punctuation to their vertical
  presentation forms and is the identity elsewhere.
- `modified_combining_class` applies hardcoded reordering exceptions
  (Sakot U+1A60, Padma U+0FC6, TSA-phru U+0F39) before indexing the
  modified combining class table by canonical combining class value.

## Provenance and dependencies

- The Default_Ignorable list, the combining-class reordering
  rationale and the function-table shape are from HarfBuzz; the file
  carries only the QOR header, so the original attribution is not
  recorded here (see findings).
- The header depends on the shaping folder's `qb` helpers (`bool_t`,
  range tests, binary search, destroy hooks). The unicode module's
  build target does not link the shaping module, so the dependency is
  header-only.