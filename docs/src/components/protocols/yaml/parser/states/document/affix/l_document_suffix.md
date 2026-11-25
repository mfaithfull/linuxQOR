# l_document_suffix

One `l-document-suffix` production: the `...` end marker line.

## Contract

- `c-document-end` consumes the three-dot marker; the class is pushed
  only where the suffix is required, so a non-marker front latches (D7).
- `s-l-comments` absorbs the marker line's trailing comment/break.
- On completion the front is a content line start, a marker line, or
  EOS.
