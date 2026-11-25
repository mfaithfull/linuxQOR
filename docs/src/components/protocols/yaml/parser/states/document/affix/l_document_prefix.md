# l_document_prefix

One `l-document-prefix` production: optional BOM plus `l-comment*`.

## Contract

- A leading `c-byte-order-mark` is consumed when present (the caller
  decides where a BOM is legal).
- `l-comment*` skips blank lines, comment lines and trailing white,
  stopping at a content column or EOS without consuming it.
- EOS after the BOM probe completes the prefix with nothing consumed.
