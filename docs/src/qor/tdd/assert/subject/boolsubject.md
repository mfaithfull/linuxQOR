# BoolSubject contract

`BoolSubject` is the subject built for `bool` expressions by `assert_that_internal`.

## Propositions

- `isTrue()` / `isFalse()` are defined directly on the subject and check the captured
  value.
- Equality propositions (`isEqualTo`, `isNotEqualTo`) come from the
  `IsEqualToPropositions` mixin.

## Behaviour on violation

A violated proposition builds a `FailMessage` carrying the assertion's file, line and the
expected/actual facts, and the message's destructor raises `qor::test::failure`. The
subject methods return `*this` so propositions chain.

## Design commitments

- The value is captured **by value** at construction: later mutation of the asserted
  expression cannot change what is judged.
- The subject inherits `Base` virtually and mixes in only the equality propositions; it
  deliberately offers no ordering or container propositions, because a bool has no
  meaningful order or size beyond truth.