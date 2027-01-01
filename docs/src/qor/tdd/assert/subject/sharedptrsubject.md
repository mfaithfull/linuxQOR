# SharedPtrSubject contract

`SharedPtrSubject<T>` is the subject built for `std::shared_ptr<T>` expressions.

## Propositions

From mixins:

- `HasValueThatPropositions` — `hasValueThat()` dereferences the shared pointer and
  returns a fresh subject over the pointee, carrying the original fail-on-error flag,
  file and line. It assumes the pointer owns an object.
- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against another shared pointer
  (pointer identity comparison).
- `IsNullPropositions` — `isNull` / `isNotNull`.

## Design commitments

- The shared pointer is captured by value, which takes its own reference count: the
  subject keeps the pointee alive for the duration of the assertion even if the asserted
  variable is reset.
- Nullness propositions are the safe entry points; `hasValueThat()` assumes ownership.