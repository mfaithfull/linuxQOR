# obexhandler.h — IOBexHandler and ObExError

The handler seam for the OBEX server. Namespace
`qor::components::protocols::obex`.

## Contract

- OBEX opcodes are standardised rather than user-defined method names, so a single
  interface with per-operation methods is used instead of JIP's name-keyed method
  registry.
- `IOBexHandler` is concrete: every method has a default, so a handler overrides only
  the operations it implements. `HandlePut` defaults to Method Not Allowed, `HandleGet`
  and `HandleFolderListing` to Not Found, `HandleSetPath` to Success; `OnConnect` and
  `OnDisconnect` are no-ops. The interface instance is therefore itself a usable null
  object, and the filter defaults a null handler to it so dispatch never null-checks.
- The session's current folder — relative to the handler root, empty for the root, moved
  by SETPATH — is passed to `HandlePut`, `HandleGet` and `HandleFolderListing`, so the
  handler places pushed objects and reads requested objects in the folder the client
  navigated to rather than always at the root.
- `HandleFolderListing` answers a GET whose Type header asks for the folder-listing
  object (OBEX 1.5 8.1.1.1). The filter passes the session's current folder, relative to
  the handler root and empty for the root, so the handler lists the right directory and
  fills the response body with the folder-listing XML object.
- `HandleSetPath` answers a SETPATH operation (OBEX 1.5 8.1.1.2). The filter passes the
  target it resolved relative to the handler root and sanitised to a single safe element,
  plus a create flag that is false when the client set the Don't-Create flag. The handler
  may create the target on disk when it is missing and create is true, or refuse by
  throwing ObExError when it is missing and create is false; the filter only moves the
  session when the handler answers successfully.
- Handlers fill the response and return; they never frame, validate or emit. The
  filter owns the connection and operation state machine, dispatch and response
  generation.
- `ObExError` mirrors `JipRpcError`: a handler throws it to answer with a specific
  OBEX response code. Any other exception escaping a handler becomes General Error.
  Throwing does not close the session for CONNECT, PUT or GET; DISCONNECT closes it
  whichever way the handler answers.

## Members

`IOBexHandler` carries no state. `ObExError` holds `m_responseCode` and `m_message`.