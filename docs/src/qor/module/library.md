# Library contract

`Library` is the representative object for a library component of the runtime: a named,
versioned unit of code that identifies itself to the module system at run time. "Library"
here is a QOR concept, not an operating-system artifact — it describes any component that
wants to declare its presence and be discoverable by the module that owns it. It is the
base class of `Module` (`module.h`).

## Identity and lifetime

- A `Library` instance carries a name and a version, both stored as `const char*` pointers.
  The constructor does not copy the strings, so the arguments must outlive the object. In
  practice these are string literals or version macros, which do.
- Instances are neither copyable nor assignable. A representative object is a unique
  participant in the chain of the module that owns it.
- Every instance is either the head of, or a node in, a singly linked chain of libraries
  (`m_Next`). The chain is the module's inventory of static libraries.

## Registration

- The constructor takes a `doRegister` flag, true by default. When set, the instance
  registers itself into the owning module's chain through `ThisModule().RegisterLibrary(this)`.
  This is why every binary that links this library must provide a `ThisModule` function:
  the declaration is supplied by `module.h` and implemented via `qor_pp_implement_module`
  or by hand. A link error naming `ThisModule` means a missing implementation, not a
  missing dependency.
- `Append(last)` attaches `last` to the end of this chain. If `last` is already present in
  the chain the walk stops and nothing is attached, so a library can never be linked into
  two places in one chain. Chaining is registration-time bookkeeping, not a runtime
  traversal service; the const accessors here exist so the owning module can manage the
  chain without exposing mutable state.
- `Module` deliberately constructs its `Library` base with registration disabled and
  performs its own registration instead; see the `Module` contract.

## The qor_module representative object

`library.cpp` defines a file-static `Library` named "Querysoft Open Runtime: Module
Library" and the accessor `qor_module()`, which returns it. This is the representative
object of the `qor_module` static library itself. It is constructed with registration
enabled, so at static-initialisation time it registers into `ThisModule()` of whichever
binary links it — the module object of that binary, created on demand as a Meyers
singleton, so there is no static-initialisation-order dependency. Consumers that want to
name the module library component call `qor_module()`.

## Guarantees and assumptions

- The chain structure is maintained by the owning module (`Module::RegisterLibrary`,
  `Module::UnregisterLibrary`); `Library` itself only exposes the raw link operations and
  never mutates another node's link except through `Append`.
- Nothing here owns or unloads code: a `Library` object is a description, not a handle to
  loaded code. Dynamic loading and lifetime belong to the host and platform layers.
- The class assumes `configuration.h` is included first, for the version macros used by
  its translation unit, and assumes a `ThisModule` implementation exists in the binary
  whenever registration is requested.