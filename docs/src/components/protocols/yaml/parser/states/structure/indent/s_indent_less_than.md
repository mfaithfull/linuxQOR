# s_indent_less_than

State for the `s-indent-less-than(n)` production: a zero-width
indentation condition.

## Contract

- Consumes nothing: succeeds when the current column is below `n` and
  pops immediately.
- At column `n` or deeper the condition fails and the input is a grammar
  error; the caller must not enter this state unless the production
  demands the condition.
