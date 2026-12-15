# direction contract (layout/direction.h)

An alternative direction vocabulary, declared in the global namespace:
`enum class Direction : unsigned int` with `invalid`, `ltr`, `rtl`,
`ttb`, `btt`, intended for layout code that may stack a primary and a
secondary direction (the file's note gives left-to-right over
top-to-bottom for English as the example).

## Contract

- Each direction is a distinct power-of-two bit, so a pair of directions
  can in principle be combined by bitwise OR.
- This encoding is not the one the shaping subset uses: `common.h`'s
  `direction_t` encodes LTR as a base value with a backward flag and a
  vertical flag. The two vocabularies are not interchangeable, and
  nothing in the tree currently consumes this header.

Provenance: QOR-authored placeholder with no HarfBuzz counterpart.