# char_run_probe_base

Cross-folder base owning the greedy character-run scanners shared by the
directive, tag-property and foundational probe bases.

## Contract

- `RunLenAt` returns the length of a maximal run of `pred()` items from a view
  offset, without consuming: `SIZE_MAX` when the ring is starved (more data
  needed), end-of-stream terminates the run.
- `UriRunAt` is the URI/tag variant of the same scan. A `%` belongs to the run
  only when it carries a complete `'%' ns-hex-digit{2}` escape, and the escape
  is consumed as one unit; a bare `%` or one truncated at end-of-stream ends
  the run before it. This is the single place the URI-escape rule is enforced,
  so every live URI/tag scan that includes `%` in its character class routes
  through it rather than matching `%` as an ordinary character.
- The scanners are read-only: they never commit; the calling production commits
  the whole accepted token.

## Decisions

- The escape rule lives in the scanner rather than in each caller because the
  character classes (`ns-uri-char`, `ns-tag-char`) accept `%` as a
  first-character discriminator only; the two hex digits are the caller's
  responsibility, and centralising that avoids the three sites drifting apart
  (ImplementYamlReviewFixes, review 3.5 fix).
