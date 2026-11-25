# l_folded_content

One `l-folded-content(n)` production: the whole block folded scalar
body.

## Contract

- The optional text group is present only when a first
  `l-nb-same-lines` group is provable past the leading blank lines and
  the auto-detected content indent; the body runs as
  `l-nb-diff-lines`.
- The chomped tail is `b-chomped-last` then `l-chomped-empty`, both in
  the header's chomp mode.
- The finished text becomes a string node applied through the env's
  pending property (anchor/tag, D8) onto the slot the parent pushed;
  the slot is not popped (D4).
