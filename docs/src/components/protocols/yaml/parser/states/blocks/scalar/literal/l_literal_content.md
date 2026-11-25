# l_literal_content

Content frame for `l-literal-content`: the optional literal text group,
the `b-nb-literal-next(n)*` joins, then the chomped tail.

## Contract

- The text group is present only when its first `l-nb-literal-text` is
  provable past the leading blank lines and the auto-detected content
  indent; otherwise the whole group is absent and the chomped tail runs.
- Each join is taken only when `NextTextLineAt` with the nb-char
  predicate proves a literal line at column n past the break and its
  blank lines; otherwise the star ends and the chomped tail owns the
  break.
- A join reached with no break at the view front is a grammar violation
  (the text line must end in a break): the state throws rather than
  ending the star.
- The finished text is applied through the env's pending property onto
  the slot the parent pushed; the slot is not popped.

## Decisions

- The inline break + blank-lines + shape scan was replaced by the shared
  `NextTextLineAt` call; its -2 result maps to the frame's defensive
  throw (ImplementYamlReviewFixes, review 2.4 factor).
