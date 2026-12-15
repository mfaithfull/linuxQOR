# scripts.h contract

`script` is an enum class over `uint32_t` whose values are ISO 15919
four-character script tags packed by `make_tag`.

## Contract

- A script value is its tag. `INVALID` is the all-zero tag
  (`tag_none`), the empty-script value of the vocabulary.
- `_MAX_VALUE` (the signed-maximum tag) and the `tag_max` helper are
  sentinels carried over from the HarfBuzz script vocabulary; nothing
  in the tree currently references them.
- The generated script table (`ucd_sc_map` in `ucdtable.h`) maps the
  `ucd_sc` accessor's index onto these enumerators. Every index the
  accessor can produce must name a script in this enum, so adding or
  removing scripts requires regenerating the enum and the table
  together. Codepoints outside the table's coverage map to `UNKNOWN`
  through the accessor's sentinel index, not to `INVALID`.
- The set of scripts matches the Unicode version the tables were
  generated for; a newer Unicode version requires regenerating both.
- `untag` splits a tag back into its four characters; it is part of
  the tag vocabulary and is currently unused by the tree.