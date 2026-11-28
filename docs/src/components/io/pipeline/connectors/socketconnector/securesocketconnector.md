# SecureSocketConnector

Decorator of `SocketConnector` that upgrades the connector's connection to TLS
without changing anything the pipeline sees. `SocketSource`, `SocketSink`,
`SessionPipeline` and protocol filters keep working with plaintext bytes: the
connector's socket is replaced by a `SecureSocket` wrapper, and every socket
operation the base connector forwards now passes through TLS transparently.

## Contract

- The TLS handshake is completed during connection establishment, not lazily
  on first I/O: `Connect()` (Plug form and `Address` form) TCP-connects through
  the base class, then wraps and handshakes; `Accept` (both forms) wraps the
  accepted socket in the server role and handshakes before returning it. A
  failed handshake fails the connect (returns false / the error code) or yields
  a null socket from Accept, having shut the raw socket down.
- The handshake runs in the I/O mode the connection will use: the async path
  when the connector has an io session (or Accept was given an io context), the
  blocking path otherwise. A `SecureSocket` fixes its BIO mode at first use, so
  callers must not mix sync and async I/O on one connection.
- `Shutdown()` guarantees a TLS `close_notify` is sent before the raw socket
  shutdown, which is what `NetworkSession::disconnect` relies on for a clean
  close. `Disconnect()` tears the TLS layer down with the connection.
- `SetRecvTimeout()` applies to the raw socket (the TLS layer forwards it), so
  an idle timed-out read ends the session like a closed one.
- Accepted sockets are returned as `SecureSocket` refs; whoever receives one
  (e.g. a server workflow handing it to a session) gets TLS for free.

## Assumptions

- The `TlsConfig` given at construction carries the certificate/key (server) or
  verification mode (client) for every connection this connector makes.
- The connector's own `AcceptAsync` is not TLS-wrapped; use the `Accept` forms
  for secure accepting.
