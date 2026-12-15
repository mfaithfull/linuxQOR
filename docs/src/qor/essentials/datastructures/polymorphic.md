# polymorphic contract

`qor::polymorphic<T, A>` is a type-erased, owning wrapper around a
single value of a type derived from `T`, constructed through an
allocator. It is derived from the Value Types library (MIT licence,
attribution kept after the QOR header); the ownership model, allocator
propagation rules and exception behaviour follow upstream semantics.

## Ownership model

- The value lives inside a heap-allocated `control_block` obtained from
  the rebound allocator `A`. The block stores the value in uninitialised
  storage and exposes `destroy`, `clone` and `move` as virtual
  operations, so copying, moving and destroying a `polymorphic` never
  depend on the concrete derived type beyond its copy/move
  constructors.
- `clone` copies the held value into a freshly allocated block; `move`
  transfers it. Both free the fresh block if construction throws, so a
  failed clone or move leaves the source untouched.
- The wrapper becomes valueless after a move that had to transfer out of
  a non-equal allocator; `valueless_after_move` reports that state, and
  `operator->`/`operator*` assert against it.

## Allocator semantics

- Copy construction selects the allocator with
  `select_on_container_copy_construction`; copy assignment and move
  assignment follow the standard propagate-on-container rules, deferring
  the allocator update until after the new control block is built so a
  throwing construction cannot leave the object half-updated.
- `swap` exchanges control blocks only when the allocators are equal or
  propagate on swap; otherwise it traps via `unreachable()`, matching
  the standard library's requirement.

## QOR adaptations

- `qor_pp_no_unique_address` (from `src/platform/compiler/compiler.h`)
  is used for the allocator member, so an empty allocator adds no
  storage. This is the one non-standard-library dependency of the file.
- The macro `qor_pp_polymorphic_has_extended_constructors` is defined
  here as a configuration point but is not consulted by any code in
  this TU; it exists so downstream builds can state their support level.

## What it assumes of callers

- `T` must be a polymorphic base with an accessible destructor, and the
  concrete type passed to the constructors must be derived from `T` and
  copy-constructible; the constraints are enforced by `requires` clauses
  at the point of construction.