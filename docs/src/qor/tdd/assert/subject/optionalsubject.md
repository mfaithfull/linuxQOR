# OptionalSubject contract

`OptionalSubject<T>` is the subject built for `std::optional<T>` expressions, where `T` is
the optional's value type.

## Propositions

From mixins:

- `HasValueThatPropositions` — `hasValueThat()` dereferences the optional and returns a
  fresh subject over the contained value, carrying the original fail-on-error flag, file
  and line. It assumes a value is present; asserting `hasValueThat()` on an empty
  optional dereferences empty and is undefined.
- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against a value of the optional's
  value type.
- `ValueContainsPropositions` — `contains` / `doesNotContain` against the contained
  value.

Defined directly:

- `isPresent()` — the optional holds a value.
- `isEmpty()` — the optional holds no value.

## Design commitments

- The optional is captured **by value** at construction, so the presence/absence judged
  is frozen at assertion time.
- Presence propositions (`isPresent`, `isEmpty`) are the safe entry points; the value
  propositions assume presence and should be chained after `isPresent()` when the optional
  may be empty.
- These two propagate the subject's fail-on-error flag into the `FailMessage`, unlike
  most subjects which build messages with the default flag; see `failmessage.md` for how
  the flag is currently consumed.