# win::Pipe

Windows named-pipe wrapper over `io::Pipe`: one handle (`m_handle`) holding
either a server pipe instance or a client end of a connected pipe.

## Contract

- The `(name, openFor, withFlags, ...)` constructor selects the role from the
  `Flags::Client` bit of `withFlags`: absent, the handle is a server instance
  created with `CreateNamedPipeW`; present, the handle is a client end opened
  with `CreateFileW` after a `WaitNamedPipeW` retry loop (3 attempts at
  500 ms) for busy or full servers.
- The name is used as-is. The caller supplies the fully prefixed
  `\\.\pipe\<name>` path; the class never prepends the prefix.
- Buffer sizes and `maxInstances` are constructor parameters with defaults
  65536/65536/`PIPE_UNLIMITED_INSTANCES`; the registered factory shape passes
  only the first three arguments, so the defaults carry the factory path.
- `openFor`/`withFlags` are the portable `io::OpenFor`/`io::WithFlags` values
  plus the win-specific `Flags` bits. `WithFlags::NonBlock` or
  `Flags::Overlapped` selects `FILE_FLAG_OVERLAPPED` on both roles. File-only
  `WithFlags` bits are invalid for pipes and are ignored.
- `Connect()` is the synchronous server-side wait for a client; it reports
  success both when the call completes and when the client connected first
  (the `ERROR_PIPE_CONNECTED` race). The overlapped form lives on the
  `async::Interface` seam, not on this class.
- `Read`/`Write` map `ERROR_BROKEN_PIPE` and `ERROR_NO_DATA` to a 0 return so
  pipeline `OnEndOfData` fires on peer close; any other failure raises through
  the error idiom.
- The destructor closes the handle it owns; the class models one handle per
  instance and does not duplicate it.

## Assumptions

- For overlapped I/O the handle must already be enrolled in an I/O completion
  port before an operation is issued; enrollment is the caller's (the async
  layer's) responsibility.
- The class is registered as the `io::Pipe` factory with the
  `(const string_t&, int, int)` parameter shape; the type registry keys one
  factory per base GUID, so server and client share this one shape.
