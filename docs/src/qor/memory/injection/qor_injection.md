# qor_injection.cpp contract

The module representative object for the injection library: the translation unit that
defines `ThisModule()` for the binary linking it, giving the dependency-injection
facilities (type registry, registration entries, di wrapper) their place in the module
system.

## The representative object

- `ThisModule()` returns a Meyers singleton `qor::Module` named "Querysoft Open Runtime:
  Dependency Injection Module", created on demand at first use. Because construction is
  lazy, there is no static-initialisation-order dependency on the module object.
- The module version is taken from the version macros supplied by the build (major, minor,
  patch compiled into the target), so the reported version always matches the built
  library.
- `ThisModule` is the declaration `module.h` requires of every binary that links a QOR
  library: `Library` registration (and therefore the module chain) depends on it existing.
  A link error naming `ThisModule` when linking this library means this file was not
  linked in.

## Build identity

- The target is a shared library (`qor_injection`) that defines `QOR_INJECTION` privately,
  which is what turns the module interface markers in the injection headers into exports
  inside this binary and imports for consumers. This translation unit is one of the
  library's sources alongside the registry instance.

## Guarantees and assumptions

- The module object's lifetime is the process lifetime; nothing here unregisters or
  tears it down.
- The file assumes `configuration.h` first and the module header's `ThisModule` contract;
  it deliberately owns no state of its own beyond the singleton.