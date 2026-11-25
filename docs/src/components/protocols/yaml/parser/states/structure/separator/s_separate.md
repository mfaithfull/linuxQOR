# s_separate

State for the `s-separate(n,c)` production: the separator demanded
before a token in context `c`.

## Contract

- In BLOCK-KEY and FLOW-KEY contexts the production degenerates to
  `s-separate-in-line`: inline white only, zero-width legal only at
  column 0.
- In other contexts it consumes the line separator: the break and the
  following complete blank lines bounded by `n` and the context.
- A demanded separator that cannot match is a grammar error; a partial
  separator at the buffer edge returns MORE_DATA and re-entry resumes
  the phase scan (idempotent).
