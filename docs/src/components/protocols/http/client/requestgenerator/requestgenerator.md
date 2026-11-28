# requestgenerator

`HTTPRequestGenerator` is a `qor::Workflow` that serializes an `HTTPRequest`
into an octet stream written into the generator `Context`'s output space.

## Contract

- The generator writes exactly one RFC 9112 `http-request`: request-line,
  header section closed by an empty line, then the message body (and, under
  chunked coding, the trailer section). It never writes bytes outside that
  grammar.
- The request-line renders the request-target form selected on the
  `HTTPRequest` (`GetRequestTarget`), so all four RFC 9110 section 7.1 forms
  are emitted as the caller selected them.
- The generator completes the message framing the caller left implicit:
  a `Host` field for HTTP/1.1 and later when the caller supplied none and the
  target URI carries an authority; a `Content-Length` for a non-empty body
  when neither `Content-Length` nor `Transfer-Encoding` was supplied; and
  `Transfer-Encoding: chunked` whenever a trailer section is to be written,
  because trailers are only legal under chunked coding.
- A caller-supplied field is never duplicated or overridden by the generator.
- Output is octet-exact: each field-line is `field-name ":" SP field-value
  CRLF`, matching the RFC 9110 OWS allowance.
- `Run` stops when the output space is exhausted and can be called again
  after the space is refilled; the workflow state survives between calls and
  the stream resumes exactly where it stopped. Once the message is complete,
  `Run` is idempotent: a further call reports completion and returns 0
  without re-running the (now empty) state stack.
- `Reset` re-arms the generator for a fresh request: it clears the complete
  flag and result, discards the state stack and re-pushes a clone of the
  initial state. `HTTPSource::SetRequest` calls it so one source can frame
  successive requests on a kept-alive connection.
- The generator assumes the `HTTPRequest` it is given outlives the run and
  that its method, target and field values are already valid tokens for the
  grammar; it does not validate them.

## Design

The workflow is a state tree pushed in reverse execution order (a state
pushes its children so the last pushed runs first). Leaf states emit one
octet or one character at a time so a full output buffer can interrupt at
any octet boundary. Composite states pop themselves from their `Resume`
callback, which the workflow invokes exactly once after their last child
pops; states that may be entered with no children guard that pop with an
entered flag.

See `state.md` for the per-state breakdown.
