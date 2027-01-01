# typeregistry.h contract

The type registry: the run-time map from class identifiers (GUIDs) to factories that can
create instances of the corresponding type. It is the lookup surface the factory layer
uses to decide which concrete object type to make when an object instance is requested —
registration entries register their factory under a GUID, and construction requests resolve
a GUID to a factory.

## Surface

- `Register(GUID, AnyObject)` inserts a factory for a class identifier. The container is
  a multimap, so a GUID may legitimately map to more than one factory; callers manage
  which one applies.
- `Unregister(GUID)` removes the entry for a class identifier; erasing an unregistered
  identifier is a no-op.
- `GetFactory(GUID)` returns the factory for a class identifier, or an empty
  `AnyObject` when nothing is registered — lookup never fails or throws, callers test for
  emptiness.
- `TheTypeRegistry()` is the module-exposed accessor returning the process-wide
  instance; the registry is reached through this single entry point, not constructed
  ad hoc by clients.

## Lifetime and design decisions

- The registry is neither copyable nor assignable; it is a unique process-wide
  participant owned by the module's translation unit (see `typeregistry.cpp`).
- Entries are type-erased as `AnyObject` (typed-any), so the registry itself knows nothing
  about the factory's concrete type; the type information travels inside the erased
  factory. This keeps the registry a pure identifier-to-factory map.
- Registration is driven by registration-entry objects (`TypeRegEntry` and friends): they
  register in their constructor and unregister in their destructor, so the registry's
  contents mirror object lifetimes and no stale factory can outlive its owner.
- The destructor clears the map explicitly; the registry holds no OS resources and owns
  no code.

## Guarantees and assumptions

- Factories stored here must remain valid for the duration of their registration; the
  registry does not copy or extend their lifetime.
- GUID uniqueness and factory correctness are the registrants' responsibility; the
  registry performs no validation beyond identifier lookup.
- The class assumes `guid.h` and `typedany.h` are available and that the module export
  macro (`QOR_INJECTION`) is defined by the owning target, so the header reads as an
  export inside the module and an import elsewhere.