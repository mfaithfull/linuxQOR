# UniquePtrSubject contract

`UniquePtrSubject<T>` is the subject built for `std::unique_ptr<T, Deleter>` expressions.

## Propositions

From mixins:

- `HasValueThatPropositions` — `hasValueThat()` dereferences the unique pointer and
  returns a fresh subject over the pointee, carrying the original fail-on-error flag,
  file and line. It assumes the pointer owns an object.
- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against another unique pointer.
- `IsNullPropositions` — `isNull` / `isNotNull`.

## Design commitments

- The unique pointer is held by **const reference**, not by value: a unique pointer is
  immovable, so the subject judges the pointer object itself and the pointee must outlive
  the subject. Unlike the shared-pointer subject, it cannot keep the pointee alive.
- Nullness propositions are the safe entry points; `hasValueThat()` assumes ownership.