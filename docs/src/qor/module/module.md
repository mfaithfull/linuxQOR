# Module contract

`Module` is the representative object for a QOR module: a named, versioned unit that
participates in the runtime's module system. It extends `Library`, inheriting the name,
version and static-library-chain machinery, and adds two responsibilities: registration
with the host, and ownership of the chain of static libraries that belong to the module.

## Construction and host registration

- The constructor takes a name, a version and a `doRegister` flag, true by default. It
  constructs the `Library` base with registration disabled — a module does not join its
  own static-library chain — and instead performs its own registration: when `doRegister`
  is set and `TheHost()` returns a host, the module calls `host->RegisterModule(this)`.
- `TheHost()` is an imported function provided by the host library (`src/framework/app/host`).
  If no host is present or linked, the module simply does not register; construction
  succeeds regardless. This makes modules usable in binaries that have no host.
- The destructor mirrors construction: it asks the host to unregister the module. A module
  that registered on construction therefore never outlives its registration.
- The module object created by `qor_pp_implement_module` is a Meyers singleton: constructed
  on first use, thread-safe since C++11, destroyed at exit. Registration therefore has no
  static-initialisation-order dependency on the host chain.

## The static-library chain

- `RegisterLibrary(library)` attaches a static library to the module's chain, appending at
  the end; it returns whether the argument was non-null. `UnregisterLibrary` removes a
  library from the chain, including the head. This is how file-static `Library` objects
  (such as the one in `library.cpp`) become visible as the module's inventory.
- `VisitLibraries(f)` invokes `f` on every library in the chain, in chain order. The
  visitor receives const pointers; the chain is not exposed for mutation beyond
  register/unregister.

## Module-of-modules hooks

- `RegisterModule` and `UnregisterModule` are virtual hooks with empty default
  implementations. The base `Module` does not keep a registry of submodules itself; the
  host overrides these hooks to maintain its `ModuleRegistry` (see `moduleregistry.h`).
  `Modules()` returns the registry pointer the host installed, which is null for a module
  that is not acting as, or hosted by, a registry-keeping module.

## Providing ThisModule

- Every module that includes this header must provide a `qor::Module& ThisModule()`
  function returning its module representation object. The macro
  `qor_pp_implement_module(_X)` implements it as a function-local static `Module` named
  `_X`, versioned from `qor_pp_ver_major`, `qor_pp_ver_minor` and `qor_pp_ver_patch` —
  the version string the macro builds does not include the build number, so a hand-written
  implementation using `qor_pp_module_ver_string` can legitimately differ from the macro
  form in Release builds. The macro also marks the function with the non-MSVC export
  marker, which is a no-op on MSVC.
- A link error naming `ThisModule` therefore means a binary linked `qor_module` but never
  provided an implementation; it is not a missing dependency.

## Guarantees and assumptions

- Modules are neither copyable nor assignable; a module object is unique per module.
- Registration with the host is best-effort and null-tolerant: no host means no
  registration, not an error.
- The class assumes `configuration.h` is included first for the export and version macros,
  and assumes the host library supplies `TheHost` when host registration is wanted.