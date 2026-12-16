# codepoint.h contract

Defines the codepoint vocabulary for the unicode folder: `codepoint_t`
is the `uint32_t` code used throughout the folder, and `UNICODE_MAX`
is the largest valid codepoint (U+10FFFF).

## Contract

- Codepoints are held as `uint32_t`. The header performs no
  validation: a `codepoint_t` can hold any `uint32_t`, and it is the
  consumer's job — the generated table accessors in `ucdtables_gen.hh` — to
  bound the value against `UNICODE_MAX` and return a sentinel outside
  it.
- `UNICODE_MAX` is a constant, not a check; nothing in the folder
  asserts that an incoming value is within range.