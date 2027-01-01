# manuallifetime.h contract

A lifetime utility for callers that must decide exactly when an object comes into existence
and when it ceases, inside storage they already own. It lives in `qor::detail` and is not part
of the public memory interface: it deliberately sits outside the reference-based scheme,
using no references, sources or allocators, and exists to serve callers that need construction
and destruction to be explicit statements in their own control flow.

## What it provides

- A slot for a value whose lifetime is governed by hand. Construction into the slot and
  destruction of the occupant are separate operations, so the period between them belongs
  entirely to the caller and no destructor interferes.
- Pointer-like and reference-like access to the occupant, so expressions written against it
  read the same as they would against a smart reference once the value exists.
- The value form constrains its construction arguments to those the type is actually
  constructible from, and reports no-throw only when the underlying operation is.

## Reference forms

- For `T&` and `T&&` the holder stores a pointer rather than an object: it binds to an object
  somebody else owns, and destruction does nothing because it never owned the referent. The
  accessors mirror the value form so both kinds can be used the same way at a call site.
- The `void` form is an empty stand-in, so a slot templated on a type can still be
  instantiated where there is no lifetime to manage.

## Guarantees and assumptions

- The slot is a single-owner location. It is not a container, does not model value semantics,
  and gains nothing from being duplicated.
- Nothing tracks whether an occupant currently exists. Accessing the slot before construction,
  destroying twice, or leaving an occupant alive past the slot's end are the caller's errors,
  and the utility cannot detect them.
- The value form assumes the storage is suitably aligned for the type and that construction and
  destruction are paired exactly once each.
- Because the reference forms never own their referent, a caller may only use them while the
  object they point at is still alive; the utility offers no way to express or check that.