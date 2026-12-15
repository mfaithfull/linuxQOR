# qor_current module contract

The translation unit that registers the `qor_current` library with the QOR
module system. It defines the module accessor that describes the library by
name and version, and nothing else: the current-thread and current-process
machinery lives in `currentthread.cpp` and `detail/threadcontext.cpp`.

## Contract

- The module accessor returns a function-local static module object, so the
  module is described once per process and the description is available on
  first use.
- The version string is assembled by the build from the project version, so
  the module reports the library version rather than a hardcoded one.
- This library must be linked into every QOR executable: the current-thread
  concept is needed even by single-threaded applications, and the per-thread
  instance holders it defines are what tie thread-scoped data to the thread.
- The library exports its interface under the `QOR_CURRENT` compile
  definition, which is what makes the marked members of `CurrentThread` and
  `ThreadContext` visible across the library boundary.

## What it assumes

- It assumes the build supplies the generated version header in release
  builds; the include is conditioned on the release configuration.
- It assumes the platform library has registered a concrete `ICurrentThread`
  before any consumer asks for thread context; the registration is the
  platform's responsibility, not this module's.