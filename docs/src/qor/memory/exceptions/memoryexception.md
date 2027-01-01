# memoryexception.h contract

The exception type for memory-layer contract violations. It derives from
`std::logic_error`, so anything that catches standard logic errors also catches it, and
its name marks the failure as a misuse of the memory system rather than a runtime
condition beyond the program's control.

## Usage

- The formatting constructor takes a `std::format`-style string and arguments, so callers
  can raise with interpolated detail without building the message by hand.
- The explicit `const char*` constructor is for plain messages.
- `base_type` names the base for callers that want to catch or rethrow in terms of the
  underlying standard type.

## Guarantees and assumptions

- Callers assume the exception carries only the message; no state about the failed
  allocation travels with it. Reporting context, if needed, is the caller's concern.
- The class assumes a working `std::format` implementation on the target toolchain.