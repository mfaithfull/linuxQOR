# ComplexSubject contract

`ComplexSubject<T>` is the subject built for `std::complex<T>` expressions.

## Propositions

All propositions come from mixins:

- `IsEqualToPropositions` — `isEqualTo` / `isNotEqualTo` against another complex value.
- `IsInPropositions` — `isIn` / `isNotIn` against a set of complex values.

The subject defines no propositions of its own; it exists to bind the value, the assertion
site (`Base`) and the mixins together.

## Design commitments

- The complex value is captured by value, so the judged value is frozen at assertion time.
- Equality of complex values is judged with `operator==`, which compares real and
  imaginary parts exactly — there is no tolerance machinery here; use the floating subject
  for tolerant comparison of real components.