# io::Pipe base implementation (pipe.cpp)

Base implementation of `qor::io::Pipe`. See `pipe.md` for the contract.

- `Open(const filesystem::Index&, int openFor, int withFlags)`: widens
  `index.ToString()` (`std::string`) to `string_t` (ASCII widening; pipe names
  are ASCII) and returns `new_ref<Pipe>(name, openFor, withFlags)`, which
  resolves through the platform type registry to `win::Pipe`.
- Constructors: default, `int fd`, `Descriptor`, copy, `Index`, `Index + eType`,
  and the 3-arg `(string_t name, int openFor, int withFlags)` factory ctor
  (base body is empty; the platform ctor owns the handle).
- `Read`/`Write`/`AsyncRead`/`AsyncWrite`/`Connect`/`Disconnect` are
  `serious("Empty base implementation.")` stubs overridden by `win::Pipe`.
- Destructor is empty: the derived class owns the platform-specific resource and
  closes it in its own destructor.
