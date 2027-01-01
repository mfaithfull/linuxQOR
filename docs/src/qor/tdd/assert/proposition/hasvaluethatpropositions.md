# HasValueThatPropositions contract

`HasValueThatPropositions<U>` enables chained assertions on the object a nullable or
optional value points to. `U` is the pointer-like type (raw pointer, `shared_ptr`,
`unique_ptr`, `std::optional`).

## Proposition

- `hasValueThat()` dereferences the value **twice** — once to take the pointer-like
  object's address, once to reach the pointee — and returns a fresh subject over the
  pointee via `assert_that_internal`, carrying the original fail-on-error flag, file and
  line. Chained violations therefore report at the original assertion site.

## Design commitments

- The proposition assumes the value is populated. Asserting `hasValueThat()` on a null
  pointer or empty optional dereferences it and is undefined; the nullness propositions
  (`isNull`, `isPresent`) are the safe predecessors.
- The mixin includes the assert umbrella and dispatches through `assert_that_internal`,
  so the pointee is re-dispatched to whatever subject matches its type — the chained
  proposition surface is the pointee type's full surface, not this mixin's.