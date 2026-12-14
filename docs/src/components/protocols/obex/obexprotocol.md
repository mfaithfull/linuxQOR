# obexprotocol.h / obexprotocol.cpp — class ObExProtocol

The OBEX protocol factory for `qor_obex`. Namespace
`qor::components::protocols::obex`.

## Contract

- OBEX is connection-oriented and length-prefixed, carried over a byte-stream
  transport, so the framing type is stream and the declared address family is
  Bluetooth with the RFCOMM protocol. The declared family is informational until an
  AF_BTH socket layer exists; the module never touches sockets.
- The factory is stateless: one instance is shared by all sessions and each session
  gets its own `ObExServiceFilter` from `GetNewRequestFilter`.
- Handler registration completes before the first accept, so the handler is
  read-only on the hot path. A null handler is defaulted by the filter to the
  `IOBexHandler` interface instance.
- Responses are generated inside the service filter, so no separate response filter
  is produced for the first cut; the base class's null response filter is inherited
  unchanged.
- The request buffer size is configurable and defaults large enough to hold a full
  object packet; it sizes the buffers of the filters the factory creates.

## Members

`m_handler`, `m_requestBufferSize`.