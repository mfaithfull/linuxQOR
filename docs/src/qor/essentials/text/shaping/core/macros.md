# core/macros contract

The shared helper-macro layer, extracted verbatim from qor_textshaping.h (plan
Step C). Everything downstream depends on it; it is internal to qor_textshaping.

- General helpers: `KBTS__UNUSED`, `KBTS__FOR`, `KBTS__ZERO`/`KBTS__ZERO_TYPE`,
  `KBTS__MAX`/`KBTS__MIN`, `KBTS__IDIV_ROUND_UP`, `KBTS__ROUND_UP_POW2`,
  `KBTS__ARRAY_LENGTH`, the `KBTS__POINTER_*` / `KBTS__ALIGN_POINTER` family,
  `KBTS__PASTE`, `KBTS__IN_SET`, `KBTS__SET32`/`KBTS__SET64`, `KBTS__BIT_WIDTH`.
- Tunables: `KBTS_LOOKUP_STACK_SIZE`, `KBTS_MAX_GPOS_LOOKUP_DEPTH`,
  `KBTS__BUCKETED_GLYPHS_PER_BLOCK`, `KBTS__DELETED_SORT_KEY`.
- Configuration: `KBTS_ASSERT`, and `KBTS_MALLOC`/`KBTS_FREE` (D4: the non-QOR
  allocation entry points, kept in the first pass and marked; see
  `shaping/status.md`).
- Byte-swap / rounding helpers: `kbts__ByteSwap16`/`kbts__ByteSwap32`,
  `kbts__Round32`, `kbts__Floor32`, `kbts__MsbPositionOrZero32`.
- Feature and glyph flags: `KBTS__FEATURE_FLAG*`, the glyph/joining feature
  masks, `KBTS_DUMP`/`KBTS_DUMPF`, `KBTS_INSTRUMENT_*`.

The block is a guarded transformation of the original (plan D7); it is included
at its extraction point in qor_textshaping.h and must keep compiling.