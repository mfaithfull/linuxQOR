# frozen bits exceptions contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). `FROZEN_THROW_OR_ABORT(err)` is the frozen
containers' single failure path: it throws `err` when exceptions are
available and calls `std::abort()` when they are not.

The no-exception condition is `FROZEN_NO_EXCEPTIONS`, MSVC without
`_CPPUNWIND`, or a non-MSVC toolchain without `__cpp_exceptions`. The
macro name and the condition are kept verbatim from upstream so frozen
containers keep their upstream failure semantics; the QOR change is the
namespace and guard renaming only.