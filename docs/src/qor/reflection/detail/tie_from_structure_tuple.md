# detail/tie_from_structure_tuple.h contract

A `std::tuple` subclass that supports de-structuring assignment from an
aggregate.

## Guarantees

- `tie_from_structure_tuple<Elements...>` inherits from
  `std::tuple<Elements&...>` and adds an `operator=` that accepts any
  aggregate `T`. On assignment, it ties the fields of `T` into the tuple
  using `make_stdtiedtuple_from_tietuple`, which assigns each field of
  the aggregate to the corresponding reference in the tuple.
- The returned reference from `operator=` allows chaining.

## Assumptions

- The assignment assumes `T` is a reflectable aggregate with the same
  number of fields as the tuple. If the counts differ, the behaviour
  depends on the underlying `std::tuple::operator=`.