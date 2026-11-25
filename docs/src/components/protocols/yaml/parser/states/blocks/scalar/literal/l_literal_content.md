# l_literal_content

One `l-literal-content(n)` production: the whole block literal scalar
body.

## Contract

- The optional text group (`l-nb-literal-text` plus
  `b-nb-literal-next(n)*`) is present only when its first line is
  provable past the leading blank lines and the auto-detected content
  indent; joins are taken only when fully provable (D2/D3).
- The chomped tail is `b-chomped-last` then `l-chomped-empty`, both in
  the header's chomp mode.
- The finished text becomes a string node recording the `literal`
  scalar style, applied through the env's pending property
  (anchor/tag, D8) onto the innermost open container; the container is
  not popped (D4).
