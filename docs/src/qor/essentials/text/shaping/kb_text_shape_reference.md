# kb_text_shape reference TU

The reference translation unit compiles the unmodified vendored
`kb_text_shape.h` (Jimmy Lefevre, zlib, v2.34a) by defining
`KB_TEXT_SHAPE_IMPLEMENTATION` and including the header.

## Contract

- Built as the dedicated static library `qor_textshaping_reference`.
- Never linked into the shipped `qor_textshaping` DLL, so the vendored
  `kbts_*` symbols stay isolated from the ported copy (plan D7).
- The header is never modified. This TU is the source of truth: golden
  outputs are generated from it and the ported copy is compared against them.
- Compiles as C; MSVC handles the declare-anywhere header in C mode.