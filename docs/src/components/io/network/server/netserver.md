# NetworkServer

Listens on a port and serves each accepted connection through a per-client
session pipeline built around a caller-supplied `pipeline::Protocol`.

## Contract

- TLS is optional and fixed at construction: the `TlsConfig` overload makes
  every accepted connection a server-role `SecureSocket`; the plain overload
  serves plaintext. A server never mixes the two on one port.
- The TLS handshake runs synchronously on the accept path, before the client
  session is posted to the task pool, because the session pipeline drives the
  socket through synchronous `ReadBytes`/`WriteBytes`. A `SecureSocket` fixes
  its BIO mode at first use, so the server must pick the mode the pipeline
  will use.
- A failed handshake is logged, the client socket is shut down, and no session
  is started for it; the listener keeps accepting.
- The negotiated ALPN protocol of a TLS client is logged once the handshake
  succeeds.

## Assumptions

- The `Protocol` ref supplied at construction is a factory template: each
  client session gets its own instance from it.
- The server owns its listener socket for its lifetime; shutdown stops the
  accept loop.
