# io::Pipe (framework)

`qor::io::Pipe` is the portable, `Descriptor`-derived base for the named-pipe
family. It carries the factory entry point, the `PipeGUID` type identity, and the
empty-base (`serious()`) contract that platform implementations override.

## Contract

- Derives from `qor::io::Descriptor`; registered under `PipeGUID`
  (`qor_pp_declare_guid_of(io::Pipe, PipeGUID)`), with an `ExternalFactory`
  (`qor_pp_declare_factory_of(io::Pipe, ExternalFactory)`).
- Construction is driven by the platform type registry. The single factory shape
  is `(const string_t& name, int openFor, int withFlags)`; the `Index` for a pipe
  carries the full `\\.\pipe\<name>` path and `win::Pipe` uses the name as-is.
- `static ref_of<Pipe>::type Open(const filesystem::Index& index, int openFor, int withFlags)`
  mirrors `File::Open`: it widens `index.ToString()` (`std::string`) to `string_t`
  and forwards to `new_ref<Pipe>(name, openFor, withFlags)`. The 1-arg form was
  removed (it could not drive the 3-param registry entry and had no callers).
- `static constexpr unsigned long cClientOpen = 0x00000010;` is the portable
  client-role bit the connector passes in `openFor`/`withFlags` to select a
  client open without including platform headers. `win::Pipe::Flags::Client`
  carries the same value.
- Async path: `AsyncRead`/`AsyncWrite` take the `async::Interface` seam by
  reference (header-only use; `qor_filesystem` links no async library). The
  async *connect* lives on the `async::Interface` seam
  (`Connect(Descriptor*, CancellationToken&&)`), not on `Pipe`.
- Portable sync virtuals `Connect()` / `Disconnect()` have `serious()` base
  bodies; `win::Pipe` overrides them.

## Empty-base idiom

`Read`, `Write`, `AsyncRead`, `AsyncWrite`, `Connect`, `Disconnect` call
`serious("Empty base implementation.")` in the base; platform classes override.
