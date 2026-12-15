# detail::any contract

A permissive helper type that can be cast-to from any type, used inside the
task library. It accepts any argument and stores nothing; its only purpose is
to sit at the end of an overload chain so that an argument which matches no
other alternative still compiles.

## Contract and caveats

- The type holds no state and makes no guarantee about the value passed to
  it. Anything that can be bound to it is accepted; nothing can be read back.
- It exists in the essentials objectcontext folder only because it is an
  "any"-shaped catch-all used by the task library. The folder purpose states
  plainly that client code should not use it: it is an internal convenience,
  not a public type-erasure facility. For a real any, use a maintained
  type-erasure container instead.
- Because it converts from everything, it can shadow more specific
  overloads if it appears in a candidate set; that is acceptable only at the
  very end of an overload set, which is how the task library uses it.