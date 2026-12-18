# qor_textshaping implementation TU

The implementation translation unit for the `qor_textshaping.h` copy. The copy
now carries the vendored `kb_text_shape` implementation itself (plan Step B
removed the `KB_TEXT_SHAPE_IMPLEMENTATION` gate), so this TU includes the
header to compile the implementation inside the `qor_textshaping` module. It
is a C++ TU: the header's qor_pp_* macros come from the QOR configuration
root, which this TU includes first.

## Contract

- The copy `qor_textshaping.h` began byte-identical to `kb_text_shape.h` and
  is transformed in guarded stages; the reference target keeps the original
  unmodified as the source of truth (plan D7).
- The `kbts_*` symbols stay inside `qor_textshaping` and never share a binary
  with the reference target (`qor_textshaping_reference`) until Step D moves
  the copy into `qor::textshaping`.
- Steps C and D decompose the copy into extracted headers and per-header TUs,
  at which point this single TU is replaced.