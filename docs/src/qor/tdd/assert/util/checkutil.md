# CheckUtil contract

`CheckUtil` is a stateless helper offering linear membership scans: does a value appear
in a range.

## Interface

- `checkIsInRange(r, value)` over a template-template container `List<T>&` and over
  `std::initializer_list<T>`. Both scan every element and return on the first
  `operator==` match.

## Design commitments

- All members are static; the struct holds no state and is never instantiated meaningfully
  beyond calling its statics.
- The scan is linear and order-insensitive: elements need only be equality-comparable
  with the value type.
- The membership propositions in `isinpropositions.h` carry their own equivalent private
  copy of this scan rather than calling `CheckUtil`; the two are behaviourally
  identical. `iteratorssubject.h` includes this header but does not currently call it.