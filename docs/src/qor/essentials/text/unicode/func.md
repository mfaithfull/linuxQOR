# func.h contract

`func.h` defines the per-codepoint unicode property interface
(`IUnicodeFunctions`) and the value types the interface exchanges:
`numeric_value_t`, `case_direction_t`, `case_fold_mode_t`,
`normalization_form_t`, `east_asian_width_t`, `special_casing_mapping_t`,
`shaping_environment_t` and `standardized_variant_t`. The interface is exported so other modules can
implement it; `UCDFunctions` (see `ucdfunctions.md`) is the implementation
in this module.

## Interface

- `IUnicodeFunctions` is a pure-virtual interface; its pure virtuals are
  declared in the public section, so an implementing module overrides and
  calls them through the public interface.
- The interface declares a virtual destructor
  (`virtual ~IUnicodeFunctions() = default;`). It is exported for other
  modules to implement, so deleting an implementation through an
  `IUnicodeFunctions*` must be well-defined; the virtual destructor makes
  polymorphic deletion safe.
- `combining_class`, `eastasian_width`, `general_category`, `mirroring`
  and `script` return the codepoint's property values. `compose` and
  `decompose` are the canonical composition / decomposition pair.
  `decompose_compatibility` returns the count of compatibility decomposition
  codepoints written to the caller's buffer, or 0 when the codepoint has no
  compatibility decomposition. The maximum sequence length is 18 codepoints
  in UCD 18.0; the caller's buffer must hold that many codepoints.
  Out-of-range codepoints return 0 with no read outside the table.
- `normalize` normalises a codepoint to the given `normalization_form_t`
  (NFC / NFD / NFKC / NFKD): it takes a caller-supplied `codepoint_t*`
  out buffer and returns the number of codepoints written. NFD and NFC use
  canonical decomposition + canonical ordering (+ greedy recomposition for
  NFC); NFKD and NFKC use compatibility decomposition + canonical
  decomposition + canonical ordering (+ greedy recomposition for NFKC).
  Totality: every codepoint and every form yields a sequence; out-of-range
  input follows the established sentinel / identity pattern.
- `property` is the generic property query keyed on `unicode_property_t`
  (from `unicodeproperty.h`): enumerated properties return a value
  ordinal, resolved with `property_value_name`; binary properties return
  0 or 1. `property_value_name` resolves an enumerated ordinal to its UCD
  value name and returns `nullptr` for binary properties and
  out-of-range ordinals.
- `script_extensions` returns `std::span<const script>` — the set of
  scripts a codepoint is commonly used in. A codepoint absent from
  ScriptExtensions.txt is single-script, so the span holds its single
  Script value. The span views static table data and never owns it.
- `numeric_value` returns `std::optional<numeric_value_t>` — the Unicode
  Numeric_Value (UnicodeData.txt field 8) as an exact rational. A
  codepoint with no Numeric_Value yields `std::nullopt`.
- `digit_value` returns `std::optional<uint8_t>` — the decimal digit value
  (0-9) for a codepoint. A codepoint's digit value is defined exactly when
  its General_Category is Nd (DECIMAL_NUMBER), and equals its Numeric_Value
  numerator. Roman numerals (Nl), vulgar fractions (No) and other numerics
  carry a Numeric_Value but are NOT decimal digits, so they yield `std::nullopt`.
  Out-of-range codepoints yield `std::nullopt`.
- `nfkc_case_fold` and `nfkc_simple_case_fold` return the NFKC case-fold
  and simple case-fold sequences from DerivedNormalizationProps.txt
  (`NFKC_CF` / `NFKC_SCF`). Both take a caller-supplied `codepoint_t*`
  out buffer and return the number of codepoints written. A codepoint
  with no fold entry is the identity (returns its own codepoint, length
  1); a codepoint whose fold is the empty string (e.g. U+00AD SOFT
  HYPHEN, UAX #44 section 4.2.11) returns length 0. The caller's buffer
  must hold the longest fold sequence; the generator reports the maximum
  (18 codepoints in UCD 18.0). These are the normalisation-based folds,
  distinct from the raw CaseFolding.txt data behind `case_fold`.
- `simple_case` returns the simple uppercase / lowercase / titlecase
  mapping (UnicodeData.txt fields 12-14) for a codepoint in the given
  `case_direction_t`. A codepoint with no mapping in that direction maps
  to itself.
- `case_fold` returns the default case-fold sequence from CaseFolding.txt
  in the given `case_fold_mode_t` mode. It takes a caller-supplied
  `codepoint_t*` out buffer and returns the number of codepoints
  written; a codepoint with no recorded folding is the identity (length
  1). The caller's buffer must hold the longest fold sequence (the
  generator reports the maximum; 3 codepoints in UCD 18.0). These are the
  raw CaseFolding.txt folds, distinct from the normalisation-based NFKC
  folds above.
- `special_casing` returns the SpecialCasing.txt candidate mappings for a
  codepoint as `std::span<const special_casing_mapping_t>`: one candidate
  per direction per row, each carrying the row's condition tags. A
  codepoint absent from SpecialCasing.txt yields an empty span (its full
  case is its simple mapping or identity). The span views static table
  data and never owns it. This is the codepoint-level primitive for full
  case: the string-level full-case code selects candidates by direction
  and applies the locale / context conditions.
- `standardized_variant` returns `std::optional<standardized_variant_t>`
  for the base + variation-selector pair. A pair that is not a
  standardised variation sequence yields `std::nullopt`. Ideographic
  (UTS #37) and emoji (UTS #51) variation sequences are not in
  StandardizedVariants.txt and are not covered.

## Value types

- `numeric_value_t` is `{ int64_t numerator; int64_t denominator; }` —
  the Numeric_Value as an exact rational, reduced by gcd with a positive
  denominator (plain integers get denominator 1). The magnitude reaches
  10^12, so int64 is required and a scaled / fixed-point encoding would
  not be exact.
- `case_direction_t` is UPPER / LOWER / TITLE — the direction of a simple
  case mapping (UnicodeData.txt fields 12-14).
- `case_fold_mode_t` selects which CaseFolding.txt statuses apply:
  SIMPLE folds with the common + simple mappings, FULL with the common +
  full mappings (strings may grow), and the TURKIC_SIMPLE / TURKIC_FULL
  variants additionally apply the Turkic replacement for uppercase I and
  dotted I (tr / az locales).
- `normalization_form_t` is NFC / NFD / NFKC / NFKD — the four normal
  forms of UTS #10: canonical composition / decomposition (NFC, NFD) and
  compatibility composition / decomposition (NFKC, NFKD).
- `east_asian_width_t` is AMBIGUOUS / FULLWIDTH / HALFWIDTH / NEUTRAL /
  NARROW / WIDE — the six East_Asian_Width property values of UAX #11
  (UCD codes A / F / H / N / Na / W). The ordinals match the generated
  `ucd_ea` table returned by `property(cp, EAST_ASIAN_WIDTH)`:
  0=A, 1=F, 2=H, 3=N, 4=Na, 5=W; an unlisted codepoint defaults to N
  (ordinal 3), consistent with UAX #11. This is the **raw** six-value
  property, distinct from the collapsed 1/2-cell model `eastasian_width`
  returns (which folds N/Na/A/H to 1 and W/F to 2); the typed enum restores
  the information the collapse discards. The string-level bulk accessor is
  `qor::EastAsianWidths` (`textproperties.md`, qor_text_plan_9 A11).
- `special_casing_mapping_t` is
  `{ case_direction_t direction; std::span<const codepoint_t> mapped;
  std::span<const std::string_view> conditions; }` — one candidate
  full-case mapping from a SpecialCasing.txt row. An empty `mapped`
  sequence means the codepoint is removed in that direction; empty
  `conditions` means the mapping is unconditional. Conditions are BCP 47
  language tags (`tr` / `az` / `lt`) and casing contexts (`Final_Sigma`,
  `After_I`, `More_Above`, `After_Soft_Dotted`, `Not_Before_Dot`),
  spelled as in the UCD file; case distinctions in the condition list are
  not significant.
- `shaping_environment_t` is ISOLATE / INITIAL / MEDIAL / FINAL — the
  shaping environments (StandardizedVariants.txt field 2: the isolate,
  initial, medial and final positions of a word) in which a standardised
  variation's appearance differs.
- `standardized_variant_t` is `{ std::string_view description;
  std::span<const shaping_environment_t> environments; }` — one
  standardised variation sequence (StandardizedVariants.txt): the
  appearance description of the base + variation-selector sequence, and
  the shaping environments in which that appearance differs. An empty
  `environments` span means the file records no environment restriction.

## Assumptions

- Callers pass `codepoint_t` values; the interface performs no validation
  beyond what each implementation does.
- The out-buffer methods (`nfkc_case_fold`, `nfkc_simple_case_fold`,
  `case_fold`) require the caller's buffer to hold the longest fold
  sequence the implementation reports; a too-small buffer is a caller
  error.