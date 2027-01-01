# memory.h contract

The base of the QOR memory layering. It declares the two traits that let a type route its
raw memory through the memory system: `source_of<T>` says where a type's raw memory comes
from (the global OS heap, a special arena, a per-thread heap), and `allocator_of<T>` says
which allocator lays out and owns the memory chunks for that type.

This header declares trait types only — it declares no state and owns nothing. It performs
no allocation itself; the allocators it names are the ones the rest of the layering
(instancers, factories, references) actually calls.

## Trait defaults

- `source_of<T>` defaults to `DefaultSource`, so a type with no declaration draws its raw
  memory from the default source.
- `allocator_of<T>` depends on the build configuration: a debug build routes to
  `DebugAllocator`, a release build to `ReleaseAllocator`. This makes debug bookkeeping
  automatic for undeclared types and is the reason consumers must keep debug and release
  builds consistent when mixing translation units that rely on the default.

## Specialisation macros

`qor_pp_declare_source_of` and `qor_pp_declare_allocator_of` are shorthands for declaring
a specialisation of the corresponding trait for a class. They are the intended way for a
type to opt out of the defaults; declaring the specialisation directly is equivalent.

## Guarantees and assumptions

- The traits are open for specialisation: adding a specialisation for a type changes how
  that type's memory flows through the layer, and code that reads `source_of`/`allocator_of`
  sees the new route automatically.
- Consumers assume the default allocators and sources named here exist and are usable on
  the target platform; this header assumes `configuration.h` machinery is available
  through its includes.
- Nothing here enforces that a declared source and allocator are compatible; that
  agreement is the responsibility of whoever declares the specialisation.