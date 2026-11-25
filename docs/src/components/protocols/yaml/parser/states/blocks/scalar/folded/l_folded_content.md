# l_folded_content

Content frame for `l-folded-content`: the optional folded text group
(one `l-nb-diff-lines` run) and the chomped tail.

## Contract

- The text group is present only when a first text line is provable past
  the leading blank lines and the auto-detected content indent: an
  nb-char character at column n (folded or spaced run type).
- When the group is absent the chomped tail runs directly; the finished
  text is applied through the env's pending property onto the slot the
  parent pushed (the slot is not popped).

## Decisions

- The first-line probe was a folded-or-spaced double probe; one nb-char
  probe replaces it because nb-char is exactly ns-char union s-white
  (ImplementYamlReviewFixes, review 2.4 factor).
