# detail/stdtuple.h contract

Conversion helpers from the internal sequence tuple to `std::tuple` and
`std::tie`.

## Guarantees

- `make_stdtuple_from_tietuple(t, index_sequence)` produces a `std::tuple`
  of copies of the fields in `t`.
- `make_stdtiedtuple_from_tietuple(t, index_sequence)` produces a
  `std::tuple` of mutable lvalue references to the fields of `t`.
- `make_conststdtiedtuple_from_tietuple(t, index_sequence)` produces a
  `std::tuple` of const lvalue references to the fields of `t`.

## Assumptions

- The `(void)t` workaround suppresses MSVC 14.1 warning C4100 about
  unreferenced formal parameters. It is not a functional difference.
- These functions are used by the public `structure_to_tuple` and
  `structure_tie` in `core.h`.