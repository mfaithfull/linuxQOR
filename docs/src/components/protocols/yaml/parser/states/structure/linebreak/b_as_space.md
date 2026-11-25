# b_as_space

State for the `b-as-space` production: one line break folded away as
separator.

## Contract

- Commits exactly one line break at the read head and pops with SUCCESS.
- A non-break character, or end of input where a break is demanded, is a
  grammar error; an undecidable break at the buffer edge returns
  MORE_DATA.
