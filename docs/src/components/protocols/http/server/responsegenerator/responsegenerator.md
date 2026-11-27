# responsegenerator

`HTTPResponseGenerator` is a `qor::Workflow` that serializes an `HTTPResponse`
into an octet stream written into the generator `Context`'s output space.

## Contract

- The generator writes exactly one RFC 9112 `http-response`: status-line,
  header section closed by an empty line, then the content (and, under
  chunked coding, the trailer section). It never writes bytes outside that
  grammar.
- The status-line renders `HTTP-version SP status-code [ SP reason-phrase ]
  CRLF`. The caller's reason phrase is used verbatim when set; otherwise the
  default phrase from `HTTPReasonPhrase` is used, and when that is empty
  (extension status codes) the SP before the phrase is omitted.
- The generator completes the message framing the caller left implicit: a
  `Date` field in IMF-fixdate form for 2xx, 3xx and 4xx responses the caller
  left undated; a `Content-Length` for a non-empty body when neither
  `Content-Length` nor `Transfer-Encoding` was supplied; and
  `Transfer-Encoding: chunked` whenever a trailer section is to be written,
  because trailers are only legal under chunked coding.
- Responses that must not carry content (1xx, 204, 304) are closed by the
  empty line: no content, no chunk framing and no trailer section are
  written for them, whatever the `HTTPResponse` still holds.
- A caller-supplied field is never duplicated or overridden by the generator.
- Output is octet-exact: each field-line is `field-name ":" SP field-value
  CRLF`, matching the RFC 9110 OWS allowance.
- `Run` stops when the output space is exhausted and can be called again
  after the space is refilled; the workflow state survives between calls and
  the stream resumes exactly where it stopped. Once the message is complete,
  `Run` is idempotent: a further call reports completion and returns 0
  without re-running the (now empty) state stack.
- `Run` returns -1 and leaves the workflow untouched when no response is set
  or the response has no valid status; the caller must supply a response with
  `IsStatusSet` true before generating.
- The generator assumes the `HTTPResponse` it is given outlives the run and
  that its field values are already valid for the grammar; it does not
  validate them.

## Design

The workflow is a state tree pushed in reverse execution order (a state
pushes its children so the last pushed runs first). Leaf states emit one
octet at a time so a full output buffer can interrupt at any octet boundary.
Composite states pop themselves from their `Resume` callback, which the
workflow invokes exactly once after their last child pops; states that may
be entered with no children guard that pop with an entered flag.

See `state.md` for the per-state breakdown and `context.md` for the output
space.
