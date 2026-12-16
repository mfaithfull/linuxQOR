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
- `unicode_funcs_t` mirrors HarfBuzz's function-table shape: a parent
  pointer, a table of function pointers with per-function user data and
  destroy hooks, now including the two generic property entries. The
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