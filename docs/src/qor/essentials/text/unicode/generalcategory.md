# generalcategory.h contract

`general_category_t` mirrors the Unicode Character Database's
General_Category property as an enum class. The enumerators carry no
explicit values: the numeric value of an enumerator is its position in
the list, and that order is the encoding the generated tables return.

## Contract

- The enumerator order must remain the UCD gc order (Cc, Cf, Cn, Co,
  Cs, then letters, marks, numbers, punctuation, symbols, separators).
  `UCDFunctions::general_category` casts the raw value from `ucd_gc`
  to this enum; reordering or inserting enumerators silently mislabels
  every lookup.
- The enum covers every gc value; there is no "other". A codepoint
  outside the tables' coverage is reported as `UNASSIGNED` by the
  table accessor rather than as an unrepresentable value.