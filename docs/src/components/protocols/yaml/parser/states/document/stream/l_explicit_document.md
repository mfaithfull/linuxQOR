# l_explicit_document

One `l-explicit-document` production: a `---` marker line plus its
document body.

## Contract

- `c-directives-end` consumes the `---` marker; the caller has already
  probed it, so a non-marker front is the caller's bug.
- The leading `s-separate` absorbs inline white and comment/break runs
  up to the document content or EOS.
- Body dispatch: `l-bare-document` for content; `e-node` plus
  `s-l-comments` for an empty document (marker, EOS, or comment/break at
  the front).
- Completes once the document tail has completed.
