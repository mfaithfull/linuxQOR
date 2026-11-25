# l_directive

One `l-directive` line of the grammar: `%` then the YAML, TAG or reserved
branch, then the `s-l-comments` tail. Consumer: the `l-directive+` loop in
`l_directive_document`.

## Contract

- The directive branch is chosen by the directive name: `YAML` and `TAG`
  demand their own branch; any other name is the reserved branch. A `YAML`
  or `TAG` name whose body does not match its own production (no version, a
  malformed handle or prefix) falls back to the reserved branch rather than
  erroring - classification failure is not a syntax error.
- The `s-l-comments` tail is the directive line's own comment/break unit
  followed by a greedy `l-comment*` loop: comment and blank lines may follow
  a directive and sit between directives, and the loop stops before the next
  content (a `%` line or a document marker).
- The line-end rule applies to every kind: directive content that does not
  end the line is a hard error, reserved directives included.
- A YAML directive whose version is present but not major 1 is a hard
  error; a minor other than 2 is a tolerated warning and the document is
  processed as 1.2. Duplicate `%TAG` handles are a hard error.
- A reserved directive warns and continues through the scoped
  `YamlWarningHandler`; it consumes its whole content line and sets no
  version or tag handle.
- A `%TAG` prefix must begin with an `ns-tag-char` and continue as
  `ns-uri-char` with valid `%XX` escapes; a prefix that fails either rule
  makes the line a reserved directive rather than a tag directive.

## Decisions

- The `l-comment*` loop reuses the `CommentLineUnit` probe rather than a
  dedicated state, matching `separator_lines_phase_base`
  (ImplementYamlReviewFixes, review 3.1 fix).
