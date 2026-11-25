# tag_property_probe_base

Folder base owning the tag-property scanning and the tag-handle-table
resolution shared by the tag property classes.

## Contract

- `PeekTagAt` tries the `c-ns-tag-property` alternatives in grammar order
  (verbatim, shorthand, non-specific) at a view offset, read-only: `SIZE_MAX`
  = more data, `0` = no tag, otherwise the total length with the resolved tag
  in `out`.
- A verbatim tag commits to its alternative once `!<` is seen: the URI must be
  a nonempty run of `ns-uri-char` with valid `%XX` escapes and must be closed
  by `>`. A malformed URI or a missing `>` is a hard error, not a fall-back to
  the shorthand alternative.
- A shorthand tag is a tag handle followed by a nonempty `ns-tag-char` suffix
  resolved through the env handle table: the primary `!` keeps the suffix as a
  local tag, `!!` expands to the core-schema prefix, a named handle is looked
  up (an unregistered named handle is a hard error). The suffix scan enforces
  the URI-escape rule, so a bare `%` ends the suffix.
- A lone `!` with no suffix is the non-specific tag `"!"`.

## Decisions

- The verbatim alternative no longer falls through to shorthand when its `>`
  is absent: `!<` is unambiguous, so treating a broken verbatim tag as a hard
  error keeps an invalid tag from being silently re-read as a different one
  (ImplementYamlReviewFixes, review 3.5 fix).
