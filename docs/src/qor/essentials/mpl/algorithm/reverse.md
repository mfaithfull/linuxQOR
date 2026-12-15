# reverse contract

`reverse<C>` reverses the order of the elements in the input pack and passes the
result to `C`; the default `C` is `listify`, so the result is a list.

The eager form `eager::reverse<List>` resolves the same reversal directly over a
sequence type, recovering its construction via `sequencify`.

Assumes `C` is a continuation producing the final sequence.