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
- An accepted connection that fails the alive check — the peer closed before
  the check ran — is logged and discarded without a session; the listener
  keeps accepting. A client dropping at connect is churn, not a server fault.
- The negotiated ALPN protocol of a TLS client is logged once the handshake
  succeeds.

## Assumptions

- The `Protocol` ref supplied at construction is a factory template: each
  client session gets its own instance from it.
- The server owns its listener socket for its lifetime; shutdown stops the
  accept loop.
- The accept path branches on the listener's address family. IP families use
  the async `AcceptEx` accept, cancelled through the cancellation token.
  Bluetooth (`AF_Bth`) cannot use `AcceptEx` — the RFCOMM NSP only guarantees
  overlapped read/write — so it accepts synchronously and enrols the accepted
  socket with the IO session for the session pipeline. The blocking accept
  cannot observe the cancellation token, so `Stop()` on a Bluetooth listener
  completes the workflow only when the next accept fails or a client arrives.
