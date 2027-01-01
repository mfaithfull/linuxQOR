# typeregistry.cpp contract

The translation unit that owns the process-wide type registry instance and exposes it
through `TheTypeRegistry()`.

## The instance

- A single file-static `TypeRegistry` in an anonymous namespace is the one registry for
  the binary. It is constructed at static-initialisation time with no dependencies, so
  there is no static-initialisation-order hazard: any registrant can reach the registry
  from its own static initialiser or from run-time code.
- `TheTypeRegistry()` returns the address of that instance and is marked `noexcept`; the
  accessor never allocates, never fails, and never returns null.

## Module interface

- The accessor carries the module interface marker (`QOR_INJECTION`), so the symbol is
  exported from the injection library and imported by every consumer. Consumers never
  define `QOR_INJECTION`; they inherit the import view.
- This translation unit, together with the module representative object
  (`qor_injection.cpp`), is what makes the injection facilities available as a shared
  library; the registry has meaning only within a binary that links it.

## Guarantees and assumptions

- The registry instance outlives every registration entry in the binary because it is
  static-storage and entries unregister from it while alive; the registry's destructor
  clearing the map runs only at process teardown.
- There is exactly one registry per binary: the instance is file-static, so multiple
  registration entries always agree on which registry they populate.
- The file assumes `configuration.h` is included first, per the project's include-order
  convention.