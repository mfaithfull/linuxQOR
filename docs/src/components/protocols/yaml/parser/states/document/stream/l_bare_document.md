# l_bare_document

One `l-bare-document` production: a document with no directives and no
`---` marker, absorbing the `s-l+block-node(-1,BLOCK-IN)` dispatcher.

## Contract

- A marker line, EOS, or a bare comment/break line at the front empties
  the node (`e-node`) and leaves the position unconsumed for the stream
  loop.
- Node dispatch at the content line is a strict probe (D2): block-scalar
  header, compact sequence/mapping frame, or flow/plain node; properties
  on their own line land in the env and attach to the following node
  (D8 capture at frame open).
- Properties followed by a block-scalar header or a node line continue
  the same chain; properties with no node to attach to latch (D7).
- The node attaches to the stream's open Document container; on
  completion the front is a content line start, a marker line, or EOS,
  and the document never crosses a marker line.
