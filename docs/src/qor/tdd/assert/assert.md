# Assert contract

`assert.h` is the entry point of the QOR assertion machinery: the two author-facing macros
and the type-dispatch layer that turns the asserted expression into a subject offering the
proposition style.

## The macros

- `qor_pp_assert_that(x)` builds a subject over `x` with fail-on-error set: a violated
  proposition fails the run. `qor_pp_expect_that(x)` builds the same subject with
  fail-on-error clear: a violated proposition is recorded and execution continues. Both
  capture `__FILE__` and `__LINE__` so failures carry source location.
- Every assertion must chain a proposition onto the subject — the macros only build the
  subject; the checking lives in the subject and proposition headers, which carry their own
  contracts.

## Type dispatch

`assert_that_internal` is overloaded on the asserted type and wraps each in the subject
matched to it:

- `bool` gets the boolean subject; integral types the integral subject; floating-point
  types the floating subject; `std::complex` the complex subject.
- Sequence containers (`std::array`, `vector`, `list`, `deque`, `forward_list`) are wrapped
  as an iterators subject over their const range.
- `std::optional`, raw pointers, `shared_ptr`, `unique_ptr` and `weak_ptr` get their own
  subjects.
- `map`/`unordered_map` share the map subject, `multimap`/`unordered_multimap` the multimap
  subject, `set`/`unordered_set` the set subject.
- `std::basic_string` and `std::basic_string_view` get the string subjects; `std::stack`
  and `std::priority_queue` their own; `std::span` is dispatched only when the library
  feature-test macro says span is available.
- Unlisted types have no overload: asserting one is a compile error, not a run-time gap.
  Adding support means adding an overload and a subject, not changing the macros.

## Role of the Adl parameter

Every overload takes a dummy `Adl` parameter. Its sole purpose is to anchor argument-
dependent lookup so the overloads are found consistently across compilers; see `adl.h`.
It carries no state and is unused at run time.

## Guarantees and assumptions

- The dispatch is exact-type oriented: reference and const qualifications are matched by
  the overload set as written, and the value is passed by value or by reference according
  to the overload selected.
- The header includes the test umbrella, so assertions are usable inside test cases and
  the failure channel is already established.
- The machinery is derived from the assertcc project (BSD 3-clause); the attribution is
  kept in the source header.