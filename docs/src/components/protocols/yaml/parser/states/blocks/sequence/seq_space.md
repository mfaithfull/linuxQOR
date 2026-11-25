# seq_space

One `s-separate(n,c)`-adjacent verifier for block sequences: proves the
promised sequence and pins the frame column.

## Contract

- Verifier over the frame: the caller's dispatch promised a block
  sequence whose first entry sits at a column at or above n
  (BLOCK-OUT) or n+1 (BLOCK-IN); the frame then pins to that column.
- A missing entry shape at the expected column is a grammar error.
- Runs `ns-l-compact-sequence(n=col)` as its only child.
