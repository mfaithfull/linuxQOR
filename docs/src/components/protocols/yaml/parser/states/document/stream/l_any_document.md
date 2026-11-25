# l_any_document

One `l-any-document` production: dispatches to the right document form
without consuming.

## Contract

- Dispatch is a strict probe (D2): `%` followed by directive-name content
  selects the directive document; a lone `%` before space/Eol/EOS is
  plain content and goes bare.
- A directives-end marker (`---`) selects the explicit document; anything
  else selectable goes bare.
- EOS with nothing pending dispatches bare (the empty-document case).
- Completes once the dispatched document child has completed.
