# l_directive_document

One `l-directive-document` production: directives followed by an
explicit document.

## Contract

- The `l-directive+` loop runs while the front is `%`; the directive
  state latches malformed input strictly (D7) and its Resume re-enters
  this loop.
- After the directives, `c-directives-end` (`---`) is required: a bare
  document after directives latches (D7), as does EOS before a marker.
- The document body is the same branch as the explicit document:
  `l-bare-document` for content, or `e-node` plus `s-l-comments` for an
  empty document.
- Completes once the document tail has completed.
