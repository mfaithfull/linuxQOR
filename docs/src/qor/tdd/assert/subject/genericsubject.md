# GenericSubject contract

`GenericSubject<T>` is the fallback subject for asserted types that have no dedicated
subject of their own.

## Propositions

Only `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against another value of the
same type. No ordering, size or containment propositions are offered.

## Design commitments

- The value is held by **const reference**, not by value: the subject judges whatever the
  referenced object holds at the moment the proposition runs. The referenced object must
  outlive the subject; the dispatch layer currently only constructs subjects inside a
  single assertion expression, so this is safe in practice, but a subject stored beyond
  the lifetime of the asserted object would dangle.
- Because equality is judged with `operator==`, `GenericSubject` is only usable for types
  that provide it.
- The class inherits `Base` through the equality mixin rather than declaring the virtual
  base directly; the mixin's virtual inheritance keeps the single-shared-instance
  guarantee intact.