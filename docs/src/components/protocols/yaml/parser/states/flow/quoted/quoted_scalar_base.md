# quoted_scalar_base

Folder base owning the quoted-scalar wrapper shared by `c-single-quoted`
and `c-double-quoted`: open quote, body child, close probe, attach.

## Contract

- The wrapper consumes the open quote, runs the body child, then requires
  the matching close quote; the accumulated text becomes a string node
  applied through the env's pending property (D8) onto the innermost
  open container, which is not popped (D4).
- The leaf supplies the quote character, the error words, and the
  scalar style (`single` or `double_`) recorded on the finished string
  node.
- `RunQuotedScalar` returns true when a child was pushed or the view is
  short (the leaf reports `MORE_DATA`), false when the scalar closed and
  attached (the leaf reports `SUCCESS` and pops its step).
- The body child is the leaf's choice: one-line body for the key contexts
  (`BLOCK_KEY`/`FLOW_KEY`), multi-line otherwise; escape and fold
  differences stay entirely in the body chains.
- An unclosed scalar at end-of-stream latches a grammar error (D7); the
  throws name the production via `label` and the quote words via `kind`.

## Decisions

- The two wrappers were byte-identical except for the quote character, the
  error words, and the body child types; the base is the frozen union
  (ImplementYamlReviewFixes, review 2.3 factor), so behaviour did not
  change and the fixture bar is the regression record.
