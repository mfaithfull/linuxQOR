# diwrapper.h contract

A convenience wrapper that binds a dependency-injected interface instance to a local
variable, so callers can hold either a constructed instance or an existing reference
without writing the construction by hand. `DIWrapper<Interface>` owns one interface
instance as `ref_of<Interface>::type` and yields it through implicit conversion or a call
operator.

## Purpose in the layering

The injection layer lets factories choose a concrete implementation at run time from the
type registry. `DIWrapper` is the client-side counterpart: it gives the consumer a
declared dependency (`qor_pp_did` / `qor_pp_dii`) whose value is resolved through the
reference layer's `new_ref<Interface>` machinery rather than through a hard-wired
construction.

## Behaviour

- Constructed from arguments: the forwarding constructor creates the instance with
  `new_ref<Interface>`, so the concrete type selected is whatever the reference layer
  resolves for `Interface` — the wrapper itself makes no decision about implementation.
- Constructed from a reference: an existing `ref_of<Interface>::type` is adopted as-is,
  letting a caller hand in an instance produced elsewhere (e.g. by a factory).
- The stored reference is returned on demand: the conversion operator and `operator()`
  both yield the same stored reference, so the wrapper behaves as a value-like handle to
  the dependency. Copying the wrapper shares the underlying reference and its lifetime
  is governed by the reference layer's RAII.

## Guarantees and assumptions

- The wrapper assumes `Interface` is a type the reference layer can create references to
  (`new_ref` and `ref_of` are meaningful for it). If the type is not resolvable through
  the reference layer, construction fails at compile time, not silently.
- Nothing here consults the type registry directly; registry-driven selection happens in
  the reference/factory layer below. The wrapper only holds and hands out the reference.
- The wrapper is `final` and deliberately has no inheritance surface: it is a binding
  device, not an interface implementation.