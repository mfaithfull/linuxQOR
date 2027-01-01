# mocks.h contract

The umbrella and configuration point for the mock library. Including it gives a translation
unit the whole `qor::mock` surface in the right order, and it is the only supported entry
point: the leaf headers assume the configuration macros this umbrella defines and then
undefines them, so including a leaf header directly does not work.

## Configuration macros

- `qor_pp_mock_default_autoexpect` (default true): whether exact-count expectations chain —
  each new `ExpectCall` implicitly requires the previously registered expectation to be
  satisfied first. Overspecified by default so working code that runs in a different order
  fails the test. Override per repository through its `autoExpect` flag, or redefine the
  macro to change the default.
- `qor_pp_mock_virt_func_limit` (default 1024): the size of the synthetic virtual tables and
  per-mock stub arrays. Raising it above 1024 is a compile-time error until the code is
  adjusted to support it.
- `qor_pp_mock_dontcare_name` (default `_`): the name of the wildcard argument object.
- `qor_pp_mock_debugbreak` and `qor_pp_mock_extra_destructor`: aliases of the configuration
  header's compiler knobs. Note that the destructor registration path keys off the compiler
  macro directly and the debug-break alias currently has no consumer in the mock code (the
  debug break in the raise macro is commented out).

## What the umbrella guarantees

- The include order is dependency-ordered internally; consumers need only the configuration
  header before it.
- The common names (`MockRepository`, `Call`, `Out`, `In`, and the wildcard `_`) are hoisted
  to the global namespace so tests use the idiom unqualified.
- Streaming and equality for `std::reference_wrapper` are added (prints as `ref(...)`,
  compares by address), supporting reference-returning mocks and reference arguments.
- The configuration macros are undefined again at the end, so they cannot leak into
  unrelated code.

## Assumptions

- The umbrella does not include `<sstream>` itself, although the call-handling and reporting
  paths use `std::stringstream`; the translation unit must supply it beforehand. The test
  suite does this by including the test framework (whose headers pull in `<sstream>`) before
  this header; `tdd.h` gets it through the assertion header.
- `comsupport.h` is deliberately not part of the umbrella: the COM helpers are opt-in and
  Windows-only (see its own contract).