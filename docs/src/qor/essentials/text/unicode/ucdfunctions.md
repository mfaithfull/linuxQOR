# UCDFunctions contract

`UCDFunctions` implements `IUnicodeFunctions` from the generated UCD
tables in `ucdtable.h`. It is the table-backed property provider of the
unicode module. `ucdfunctions.h` declares the class and the Hangul
helpers; `ucdfunctions.cpp` defines the table-backed lookups.

## What it guarantees

- `general_category` is the table's gc value cast to
  `general_category_t`; `script` is the script map entry at the
  table's script index; `mirroring` adds the table's signed mirroring
  delta to the codepoint, so a codepoint with no mirroring maps to
  itself.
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
- `decompose_compatability` always reports no compatibility
  decomposition; compatibility decomposition is deliberately not
  provided by this implementation.
- All lookups are total over `codepoint_t`: the table accessors bound
  the input and return sentinels outside their coverage, so no lookup
  can read outside the tables.

## Current state

- `combining_class` and `eastasian_width` are declared as overrides
  but have no definitions in this translation unit — their bodies are
  commented out — so `UCDFunctions` cannot be instantiated until they
  are provided. The tables already carry combining class data, so the
  missing definitions are table lookups rather than new data.

## Assumptions

- Callers pass `codepoint_t` values; there is no validation beyond the
  tables' own bounds.
- The Hangul constants are the Unicode standard syllable decomposition
  constants; changing them means regenerating against a different
  Unicode version.