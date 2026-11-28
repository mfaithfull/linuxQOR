# SecureSocket

Decorator over a platform `Socket` that routes plaintext I/O through OpenSSL
TLS. One portable implementation serves both platforms. The wrapper is never
enrolled with an io context: only the inner socket is, and the async operations
drive the inner socket's `AsyncReceive`/`AsyncSend` between OpenSSL
`WANT_READ`/`WANT_WRITE` resumptions.

## Contract

- The BIO mode is fixed at first use and must not be mixed: the sync path
  (`Handshake`, `Receive`, `Send`) attaches a socket BIO over the inner
  socket's descriptor; the async path (`HandshakeAsync`, `AsyncReceive`,
  `AsyncSend`) attaches a memory-BIO pair driven through the inner socket's
  async operations. Mixing the two on one connection is a caller error.
- The async path never blocks on the transport while it holds unflushed
  ciphertext. OpenSSL can report `WANT_READ` with a flight still queued in the
  write BIO (TLS 1.3 sends its flight before needing input), so every wait for
  inbound ciphertext is preceded by flushing pending output. Without this the
  two endpoints deadlock waiting for each other.
- TLS failures are reported in their own code space: `TLS_ERROR_BASE | the
  OpenSSL SSL_get_error value`. These codes are positive and distinguishable
  from the negative socket error codes; `IsTlsErrorCode()` identifies them.
  Callers must not treat a TLS error code as a byte count.
- A failed TLS operation marks the connection failed: later operations return
  the recorded TLS error rather than retrying, and the error is flyer-reported.
- `Shutdown`/`AsyncShutdown` send a TLS `close_notify` before shutting the
  inner socket down; the destructor does the same for a connection that
  handshaked and never failed.
- ALPN is offered by the client from `TlsConfig::m_alpnProtocols` and selected
  by the server from the same list; the negotiated protocol is available from
  `GetNegotiatedProtocol()` after a successful handshake.
- `Accept` returns the accepted connection already wrapped as a server-role
  `SecureSocket` carrying the listener's config.

## Assumptions

- The inner socket is a real transport socket (or an in-memory stand-in with
  the same contract); the wrapper never closes it implicitly beyond forwarding
  `Shutdown`.
- `TlsConfig` carries certificate/key material (server) or verification mode
  (client) as file paths or inline PEM, and outlives the socket's CTX.
- One TLS endpoint per thread for the async path: the memory-BIO pumps are
  not safe for concurrent use on one instance.
