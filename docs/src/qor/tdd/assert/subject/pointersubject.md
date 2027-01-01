# PointerSubject contract

`PointerSubject<T>` is the subject built for raw pointer expressions.

## Propositions

From mixins:

- `HasValueThatPropositions` — `hasValueThat()` dereferences the pointer and returns a
  fresh subject over the pointee, carrying the original fail-on-error flag, file and line.
  It assumes the pointer is non-null.
- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against another pointer.
- `IsNullPropositions` — `isNull` / `isNotNull`.

## Design commitments

- The pointer value is captured by value: the judged pointer is frozen at assertion time,
  so reassigning the asserted variable afterwards does not change what is judged.
- Nullness propositions are the safe entry points; `hasValueThat()` assumes non-null and
  should be chained after `isNotNull()` when the pointer may be null.