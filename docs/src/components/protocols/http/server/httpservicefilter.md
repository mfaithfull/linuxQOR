# HTTPFilter

`src/components/protocols/http/server/httpservicefilter.h`
`src/components/protocols/http/server/httpservicefilter.cpp`

## Intent

The server-side protocol filter of the HTTP pipeline: it widens the byte
stream into parser code points, runs the request grammar, answers each complete
request, and generates the response bytes into its sink buffer for the session
to flush to the socket.

## Contract

- The filter is per-connection: `HTTPProtocol::GetNewRequestFilter()` builds
  one per accept (see `../protocol.md`).
- Ctor `(scheme, itemCount, handlers)`: `itemCount` sizes both buffer windows;
  `handlers` is the protocol's shared `HTTPHandlerRegistry` ref
  (`handler/handlerregistry.md`). The default null registry keeps the
  hardcoded Hello-World/redirect/405 dispatch so existing constructions and
  tests are unchanged until dispatch is exercised (D72).
- `WriteAcknowledge` consumes the source window, feeds the parser, and handles
  every complete request sitting in the code buffer - one TCP segment can carry
  request N's body plus request N+1's headers. It reports through `itemCount`
  how many units it placed in the sink buffer, so the pipeline pushes the
  response size, not the request size.
- Keep-alive is decided per request per RFC 9112 section 9.6.1.1 and exposed
  through `KeepAlive()` for the session's connection policy.
- The scheme is private to the filter; handlers needing it (the example's
  redirect) take it in their own ctor (D75).

## Assumptions of callers

- The session pumps the pipeline and flushes the sink; the filter never touches
  the socket.
- Registration on the injected registry completed before the first accept.

## Decisions

- The code buffer widens bytes to `uint32_t` code points because the request
  grammar matches code points, mirroring `HTTPSink` on the client side.
- `FinalParse` is never used: a live connection has no end of stream, so a body
  still waiting for octets stays parked until the next call feeds it.
