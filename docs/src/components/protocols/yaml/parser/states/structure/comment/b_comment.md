# b_comment

State for the `b-comment` production: one line break, or the
end-of-input alternative.

## Contract

- Commits exactly one line break at the read head and pops with SUCCESS.
- At true end of input the production matches zero-width and succeeds.
- A non-break character where a break is demanded is a grammar error
  (Serious); an undecidable break (buffer edge, not EOS) returns MORE_DATA.
