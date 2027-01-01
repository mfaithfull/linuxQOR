# StringSubject contract

`StringSubject<T>` is the subject built for `std::basic_string` expressions, over any
character type and traits.

## Propositions

From mixins:

- `HasLengthPropositions` — `hasLength` / `hasLengthThat`.
- `HasSizePropositions` — `hasSize` / `hasSizeThat` (instantiated against `std::string`).
- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo`.
- `IsEmptyPropositions` — `isEmpty` / `isNotEmpty`.

Defined directly:

- `contains(other)` / `doesNotContain(other)` — substring search via `find`.
- `startsWith(other)` / `endsWith(other)` — anchored match: the argument is wrapped in
  `^` / `$` and run through `std::regex_search`, so the argument is interpreted as a
  regex-anchored pattern, not as a literal prefix/suffix.
- `containsMatch(str)` / `doesNotContainMatch(str)` — `std::regex_search` with the
  argument as the pattern.
- `matches(str)` / `doesNotMatch(str)` — `std::regex_match`, the argument must match the
  **whole** string.

## Design commitments

- The string is held by const reference and must outlive the subject.
- Regex-based propositions treat their argument as a pattern: metacharacters in the
  argument are interpreted. A literal prefix/suffix check must escape them or use the
  substring propositions.
- Failure messages stream the string value, which requires the character type to be
  streamable.