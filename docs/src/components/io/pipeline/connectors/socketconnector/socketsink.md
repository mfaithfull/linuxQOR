# SocketSink

Pipeline sink that writes bytes to the socket held by its `SocketConnector`.

## Contract

- `WriteBytes` returns the number of bytes accepted by the socket and `0` for
  any failure; it never returns an error code as a byte count.
- Failures are reported in two distinct classes: a `SecureSocket` TLS failure
  (a positive code in the TLS error space, see `IsTlsErrorCode`) is flyer-
  reported as a serious TLS write error, while an ordinary negative socket
  error is flyer-reported as a continuable socket write error. A write on a
  disconnected connector is continuable and yields `0`.
- The sink is transport-agnostic: whether the connector's socket is plaintext
  or TLS-wrapped is invisible here, because the TLS transform lives in the
  socket layer.

## Assumptions

- The connector owns the socket's connection state; the sink only asks whether
  it is connected before sending.
