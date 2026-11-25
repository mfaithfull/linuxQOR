# c_b_block_header

One `c-b-block-header(n)` production: the `|`/`>` header line.

## Contract

- The ctor seeds the env's block-scalar state: parent indent n, no
  explicit digit, CLIP chomp.
- The indentation indicator (digit 1-9) and the chomping indicator
  (`-`/`+`) may appear in either order, each optional; neither present
  means CLIP and auto-detected indent.
- The header line ends with `s-b-comment` (trailing comment plus the
  line break).
