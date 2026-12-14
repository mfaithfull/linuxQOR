# obexhandler.h — IOBexHandler and ObExError

The handler seam for the OBEX server. Namespace
`qor::components::protocols::obex`.

## Contract

- OBEX opcodes are standardised rather than user-defined method names, so a single
  interface with per-operation methods is used instead of JIP's name-keyed method
  registry.
- `IOBexHandler` is concrete: every method has a default, so a handler overrides only
  the operations it implements. `HandlePut` defaults to Method Not Allowed and
  `HandleGet` to Not Found; `OnConnect` and `OnDisconnect` are no-ops. The interface
  instance is therefore itself a usable null object, and the filter defaults a null
  handler to it so dispatch never null-checks.
- Handlers fill the response and return; they never frame, validate or emit. The
  filter owns the connection and operation state machine, dispatch and response
  generation.
- `ObExError` mirrors `JipRpcError`: a handler throws it to answer with a specific
  OBEX response code. Any other exception escaping a handler becomes General Error.
  Throwing does not close the session for CONNECT, PUT or GET; DISCONNECT closes it
  whichever way the handler answers.

## Members

`IOBexHandler` carries no state. `ObExError` holds `m_responseCode` and `m_message`.