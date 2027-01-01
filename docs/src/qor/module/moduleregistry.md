# ModuleRegistry contract

`ModuleRegistry` is an ordered collection of live `Module` objects, maintained by the
host. It is the registry the module system consults to know which modules are currently
present, and it is the destination of the host's `RegisterModule`/`UnregisterModule`
hooks. The host library holds a single registry and points its own `Module::Modules()`
at it.

## Behaviour

- `Register(module)` appends the module to the registry. `Unregister(module)` removes the
  first matching entry and is a no-op when the module is not present; the lookup uses
  pointer comparison, which is why it is safe to declare noexcept.
- `VisitModules(f)` invokes `f` on every registered module, in registration order.
- The destructor empties the registry. Entries are raw pointers: the registry observes
  modules, it does not own them. Lifetime is therefore guaranteed by the module system
  itself — a `Module` unregisters from the host in its destructor, so a registry entry
  cannot outlive the module it names, provided modules are destroyed through normal
  lifetime rather than leaked mid-registration.

## Guarantees and assumptions

- The registry performs no synchronisation of its own. It assumes registration and
  unregistration are serialised by its callers; in practice this holds because
  registration happens at static-initialisation and host startup, before concurrent use.
- The class is final and not copyable; there is one registry per host, created as a
  static object owned by the host translation unit.
- It assumes `module.h` provides the `Module` type it stores pointers to, and makes no
  assumptions beyond that about module state.