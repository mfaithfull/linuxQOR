# HTTPProtocol

`src/components/protocols/http/protocol.h`
`src/components/protocols/http/protocol.cpp`

## Intent

The server-side HTTP pipeline protocol: a stateless factory (per
`src/framework/data/pipeline/protocol.h`) that hands each accepted connection
its own request filter, and the object on which an application configures the
server - scheme, buffer budget, and the path/verb handler registrations.

## Contract

- `GetNewRequestFilter()` builds a fresh `HTTPFilter` per connection (see
  `server/httpservicefilter.md`), passing the scheme, the request buffer size,
  and the protocol's shared `HTTPHandlerRegistry` ref. Its signature is the
  `pipeline::Protocol` one and must not change: `SessionPipeline` depends on it
  (D71).
- `AddHandler(path, verbs, handler)` and `SetFallbackHandler(handler)`
  configure the registry the protocol owns (`server/handler/handlerregistry.md`).
  Registration is construction-time setup: it must complete before the first
  `NetworkServer` accept, after which the table is read-only on the hot path
  and needs no locking (D71).
- `GetRequestBufferSize()` returns the buffer size handed to each request
  filter; `SetRequestBufferSize(itemCount)` overrides the 16384 default. That
  size is also the chunk budget streamed response bodies move through (D77),
  so it must be set before the pipeline is built.
- `GetNewResponseFilter()` is a pass-through: the generated response bytes go
  straight to the socket untransformed.
- `GetScheme()` reports the scheme the endpoint serves; the filter uses it for
  scheme-aware logging and the example's redirect handler.
- `GetReasonPhrase` forwards to `HTTPReasonPhrase` (`reasonphrase.md`).

## Assumptions of callers

- The protocol object outlives every filter it created: filters hold a shared
  ref of the registry, but the protocol must stay alive for the servers using
  it.
- Callers register handlers between constructing the protocol and handing it to
  a `NetworkServer`; late registration races accepts and is unsupported.

## Decisions

- The registry lives on the protocol, not the filter, because filters are
  per-connection and the registration window is the protocol's construction
  (D71).
- The buffer budget is a plain member with a setter rather than a ctor
  parameter so the default 16384 stays and tests can shrink the window to
  exercise multi-pump streaming.
