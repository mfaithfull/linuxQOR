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
- `decompose_compatability` always reports no compatibility
  decomposition; compatibility decomposition is deliberately not
  provided by this implementation.
- `property` dispatches to the generated per-codepoint accessor for the
  requested `unicode_property_t`: enumerated properties (bc, blk, lb,
  gcb, sb, wb, hst, jt, jg, InSC, InPC, vo, age, numeric type) return a
  value ordinal, binary properties return 0 or 1. `property_value_name`
  resolves an enumerated ordinal to its canonical UCD short name from
  the generated name tables, and returns `nullptr` for binary
  properties and out-of-range values.
- All lookups are total over `codepoint_t`: the table accessors bound
  the input and return sentinels outside their coverage, so no lookup
  can read outside the tables.

## Current state

- Every `IUnicodeFunctions` override is defined. `combining_class` and
  `eastasian_width` were the last two left commented out (D173) and are
  now table lookups against `ucdtables_gen.hh`, so `UCDFunctions` can be
  instantiated. Consuming it from another module still requires linking
  `qor_unicode` and exporting its symbols (D173 option 1).
- The Phase 2 generic property query is implemented: 71 properties
  (14 enumerated, 57 binary) are generated from DerivedAge.txt,
  PropertyValueAliases.txt, the break/vo/hst/jt/jg/InSC/InPC files,
  Blocks.txt, PropList.txt and DerivedCoreProperties.txt. Multi-valued
  properties (InCB, Script_Extensions), rational Numeric_Value and
  normalisation QC are deferred. `test/text/test_unicode_functions.cpp`
  exercises the public interface against verified UCD values.
- The superseded Unicode-15-era table `ucdtable.h` is no longer included
  by this translation unit; it remains in the tree but nothing includes it.
- `eastasian_width`'s cell-width mapping (W/F -> 2, else 1) is a chosen
  interpretation; the interface only promises a plausible `unsigned int`
  and no caller pins a different convention yet.

## Assumptions

- Callers pass `codepoint_t` values; there is no validation beyond the
  tables' own bounds.
- The Hangul constants are the Unicode standard syllable decomposition
  constants; changing them means regenerating against a different
  Unicode version.