# typeidentity.h contract

Identity traits for types participating in the injection system: a stable identity key
(`id_of`), a human-readable name (`name_of`), and a GUID (`guid_of`) by which the type
registry keys its factories. The header establishes the identity vocabulary the registry
and its registration entries share.

## Identity surfaces

- `id_of<T>` yields a `std::type_index` for `T`. The compiler-conditional definition
  exists because some toolchains cannot form `constexpr` type indexes at compile time;
  the contract is the identity value, not its evaluation timing.
- `name_of<T>` yields the demangled name of `T` via the platform compiler layer. Names
  are for diagnostics and reporting; they carry no identity guarantees across binaries.
- `guid_of<T>` yields the GUID identifying `T` in the type registry. The default is the
  null GUID: an unregistered type resolves to "no identity", which is how the system
  distinguishes types that have never opted in to registration.

## Specialisation

- `qor_pp_declare_guid_of(_CLASS, _GUID)` specialises `guid_of` for a class, binding it
  to a caller-supplied GUID constant. Registration entries (`TypeRegEntry` and its
  parameterised variant) register and unregister against `guid_of<I>::guid()`, so a type
  that wants registry-driven construction must have a meaningful GUID declared this way;
  the default null GUID means it is effectively invisible to the registry.

## Guarantees and assumptions

- The traits are stateless and constexpr-friendly where the toolchain allows; identity
  queries have no side effects and no lifetime concerns.
- GUID uniqueness is the caller's responsibility: the header provides no allocation or
  collision checking, and two classes bound to the same GUID collide in the registry.
- The header assumes the platform compiler layer provides `demangle<T>()` and that
  `guid.h` supplies `GUID` and `null_guid`.
- `typeidentity.h` is deliberately central enough that its position may move; nothing
  here depends on the injection module's boundaries, only on essentials and platform.