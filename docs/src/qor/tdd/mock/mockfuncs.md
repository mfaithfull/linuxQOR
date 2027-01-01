# mockfuncs.h contract

`mockFuncs<Z, Y>` derives from `mock<Z>` and carries the stub functions that the synthetic
virtual tables point at for registered functions. Each stub knows its registration id `X` as
a template parameter, so the library can map a vtable slot back to its registration.

## The stubs

- `expectation<X, Args...>` is the instance stub: it recovers the real mock from the vtable,
  reports a call to a zombie mock if the mock is already dead, translates the registration id
  to the function's (base offset, slot) pair, and dispatches to the repository's expectation
  machinery for the return value.
- `static_expectation<X, Args...>` is the same for free functions registered through
  `Replace` (detail/replace.md); it has no mock and dispatches on the repository instance
  holder instead.
- The `__stdcall` variants exist for the 32-bit Windows COM calling conventions; the static
  stdcall variant exists only on 32-bit Windows.
- The void specialisation dispatches through the void expectation path, which needs no return
  value.

## Guarantees and assumptions

- The class cannot be instantiated (its constructor is private and undefined): it exists only
  as a source of member-function pointers installed into synthetic tables.
- Zombie reporting does not stop the stub on its own: with the default reporter the report
  throws, but a custom reporter that returns lets dispatch continue into the repository.
- The stubs assume the repository they were registered with is still the active one, since
  reporting goes through the global instance holder.