# combiningclass.h contract

Defines `combining_class_t`, the vocabulary of Unicode canonical
combining classes used for reordering. The header is enum-only; the
HarfBuzz-derived modified-combining-class table was removed as dead
code (see Provenance below).

## Provenance

The reordering values and their rationale — Hebrew SBL diacritic
ordering, moving Arabic shadda before other marks, Telugu length
marks, Thai sara u/u, Lao vowel signs, Tibetan multi-vowel ordering —
were derived from HarfBuzz's shaping work. The header carried only
the QOR license, so the original HarfBuzz attribution was not recorded
here. The modified-combining-class table and its `HB_MODIFIED_COMBINING_CLASS_*`
macros were deleted as orphaned code: their only consumer,
`modified_combining_class`, was removed by HEAD 9f7fe4db. The
provenance rationale is preserved here as a record of what was
removed and why.

## Contract

- The enum enumerates selected canonical combining class values. It
  is used numerically, not as a closed set: unnamed CCC values are
  still valid numeric results, and callers must not assume every
  `combining_class_t` value has a named enumerator.
- The enum is the only public interface of this header. It provides
  the named constants for the combining-class values that QOR's
  shaping and reordering code references directly.