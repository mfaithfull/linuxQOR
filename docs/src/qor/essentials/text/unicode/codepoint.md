# codepoint.h contract

Defines the codepoint vocabulary for the unicode folder: `codepoint_t`
is the `uint32_t` code used throughout the folder.

## Contract

- Codepoints are held as `uint32_t`. The header performs no validation:
  a `codepoint_t` can hold any `uint32_t` value.
- Bounding of out-of-range codepoints and the sentinels returned for them
  belong to the generated table accessors, whose contract is recorded in
  `ucdtables_gen.md`.