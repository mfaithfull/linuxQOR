---
Type: Plan
Title: "Cover every property and value set"
Parent: ../plan.md
Level: 2
Cursor: 7
Items:
  - Title: Pin the break, Indic and control properties
    Status: Atomic
    Content:
  - Title: Pin the case and ignorable properties
    Status: Atomic
    Content:
  - Title: Pin the grapheme and IDS properties
    Status: Atomic
    Content:
  - Title: Pin the other-alphabetic properties
    Status: Atomic
    Content:
  - Title: Pin the pattern and misc properties
    Status: Atomic
    Content:
  - Title: Pin the remaining properties
    Status: Atomic
    Content:
  - Title: Resolve every enumerated value set
    Status: Atomic
    Content:
---

## Goal

Pin all 57 uncovered `unicode_property_t` entries with assertions verified against the raw UCD, and round-trip every enumerated property's full value set through `property_value_name`.

## Resume

`Cursor: 7` - executed (17 Dec 2026): all seven Atomic leaves closed; 57 of 57 uncovered properties pinned across the six slices, and all 20 enumerated value sets round-tripped through `property_value_name`.

## Context

Inherited from `../plan.md` and the root: the review's property gap re-scoped at charting - ~21 of 78 properties touched; 57 uncovered (7 enumerated without name-resolution coverage, 50 binary); no round-trip test that `property_value_name` covers every enumerated property's full value set. The 7 uncovered enumerated properties are GRAPHENE_CLUSTER_BREAK, SENTENCE_BREAK, WORD_BREAK, JOINING_GROUP, INDIC_SYLLABIC_CATEGORY, INDIC_POSITIONAL_CATEGORY, VERTICAL_ORIENTATION.

Unit ownership: the six slices own the 57 concrete-codepoint assertions (10/10/10/10/10/7, every property owned exactly once, in `unicodeproperty.h` declaration order); item 7 owns the ordinal-range round-trip over all 19 enumerated value sets. Slice 1 pins the 7 uncovered enumerated properties' value and name on concrete codepoints; item 7 pins their full ordinal ranges - different units, no overlap.

Ground truth per property is the raw UCD under `src/qor/essentials/text/unicode/ucd/`: DerivedCoreProperties.txt and PropList.txt for binary properties, the break files (GraphemeClusterBreak, SentenceBreak, LineBreak, WordBreak), PropertyValueAliases.txt for enumerated short names, HangulSyllableType/IndicPositionalCategory/IndicSyllabicCategory/VerticalOrientation for their ordinals. Every assertion's codepoint is chosen so both the positive and (where cheap) negative member of the property are pinned.

## Decisions

Inherited from the root and parent plans, linked not restated: D3, D8, D17, D78, D177. Locked here: assertions land in `test/text/test_unicode_functions.cpp` (registered at `test/CMakeLists.txt:84`); the round-trip's value counts are emitted by the generator into `ucdtables_gen.hh`, not hand-copied, so regeneration keeps them honest.

## Pin the break, Indic and control properties

Units (10): GRAPHENE_CLUSTER_BREAK, SENTENCE_BREAK, WORD_BREAK, JOINING_GROUP, INDIC_SYLLABIC_CATEGORY, INDIC_POSITIONAL_CATEGORY, VERTICAL_ORIENTATION, ASCII_HEX_DIGIT, BIDI_CONTROL, CASED.

- The seven enumerated: verify the ordinal of a codepoint carrying each value against its source file, assert `property()` returns it and `property_value_name` resolves the UCD short name. This closes the review's "no name-resolution coverage" gap for these seven.
- The three binary: assert 0/1 on codepoints verified against their source files (ASCII_HEX_DIGIT from UnicodeData.txt; BIDI_CONTROL from BidiMirroring/PropList sources; CASED from DerivedCoreProperties.txt).
- Stop: `QORTest` runs `[OK](n/n)` exit 0; every listed id has an assertion; re-read of the case list prints the id count 10 of 10.

## Pin the case and ignorable properties

Units (10): CASE_IGNORABLE, CHANGES_WHEN_CASEFOLDED, CHANGES_WHEN_CASEMAPPED, CHANGES_WHEN_LOWERCASED, CHANGES_WHEN_TITLECASED, CHANGES_WHEN_UPPERCASED, DASH, DEFAULT_IGNORABLE_CODE_POINT, DEPRECATED, DIACRITIC.

- All binary, from DerivedCoreProperties.txt and PropList.txt. DEFAULT_IGNORABLE_CODE_POINT closes the review's is_default_ignorable drift item with a test: the generated property replaces the removed hardcoded Unicode-14.0 list, and the assertion pins it against UCD 18.0.
- Stop: `QORTest` runs `[OK](n/n)` exit 0; every listed id has an assertion; re-read prints 10 of 10.

## Pin the grapheme and IDS properties

Units (10): EXTENDER, GRAPHEME_BASE, GRAPHEME_LINK, HEX_DIGIT, HYPHEN, IDEOGRAPHIC, IDS_BINARY_OPERATOR, IDS_TRINARY_OPERATOR, IDS_UNARY_OPERATOR, ID_COMPAT_MATH_CONTINUE.

- All binary, from DerivedCoreProperties.txt and PropList.txt. GRAPHEME_BASE/GRAPHEME_LINK/GRAPHEME_EXTEND complete the Grapheme_Core property family (GRAPHEME_EXTEND is already pinned).
- Stop: `QORTest` runs `[OK](n/n)` exit 0; every listed id has an assertion; re-read prints 10 of 10.

## Pin the other-alphabetic properties

Units (10): ID_COMPAT_MATH_START, JOIN_CONTROL, LOGICAL_ORDER_EXCEPTION, MATH, MODIFIER_COMBINING_MARK, NONCHARACTER_CODE_POINT, OTHER_ALPHABETIC, OTHER_DEFAULT_IGNORABLE_CODE_POINT, OTHER_GRAPHEME_EXTEND, OTHER_ID_CONTINUE.

- All binary. The OTHER_* family mirrors its base property; NONCHARACTER_CODE_POINT and LOGICAL_ORDER_EXCEPTION pin the derived-core edge classes.
- Stop: `QORTest` runs `[OK](n/n)` exit 0; every listed id has an assertion; re-read prints 10 of 10.

## Pin the pattern and misc properties

Units (10): OTHER_ID_START, OTHER_LOWERCASE, OTHER_MATH, OTHER_UPPERCASE, PATTERN_SYNTAX, PATTERN_WHITE_SPACE, PREPENDED_CONCATENATION_MARK, QUOTATION_MARK, RADICAL, REGIONAL_INDICATOR.

- All binary, from DerivedCoreProperties.txt and PropList.txt. REGIONAL_INDICATOR pins the U+1F1E6..U+1F1FF class.
- Stop: `QORTest` runs `[OK](n/n)` exit 0; every listed id has an assertion; re-read prints 10 of 10.

## Pin the remaining properties

Units (7): SENTENCE_TERMINAL, SOFT_DOTTED, TERMINAL_PUNCTUATION, UNIFIED_IDEOGRAPH, VARIATION_SELECTOR, XID_CONTINUE, XID_START.

- All binary. SOFT_DOTTED matters beyond coverage: fullcase.cpp's After_Soft_Dotted context reads it, so the assertion pins the property the context scan depends on. XID_START/XID_CONTINUE complete the XID family (ID_START/ID_CONTINUE already pinned).
- Stop: `QORTest` runs `[OK](n/n)` exit 0; every listed id has an assertion; re-read prints 7 of 7. Coverage total: 57 of 57 uncovered properties pinned.

## Resolve every enumerated value set

Units (3): `tools/ucd-tables/gen_ucd_tables.py` edit, regeneration of `ucdtables_gen.hh`, one round-trip case in `test/text/test_unicode_functions.cpp`.

- Generator: emit a per-enumerated-property value-count table (19 entries) into the generated header, derived from the generated name tables - never hand-copied.
- Round-trip case: for each of the 19 enumerated properties, iterate ordinals 0..count-1 asserting `property_value_name` returns non-null, and assert `property_value_name(prop, count)` returns nullptr. This is the review's "round-trip test that property_value_name covers every enumerated property's full value set", and it pins the full ordinal range of the seven uncovered enumerated properties.
- Stop: regeneration exits 0 with the count table emitted; `QORTest` runs `[OK](n/n)` exit 0; the round-trip case covers 19 of 19 enumerated properties.