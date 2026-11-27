# client/responseparser/bodytoken

`body` is the resumable parser state that consumes the HTTP response
message-body after the header section.

## Contract

- `Prepare` (guarded to run once) scans the already-parsed header nodes:
  it pops the nodes above the `ResponseNode`, reads the status code,
  `Content-Length` and `Transfer-Encoding` from them, then restores the
  stack so `response::Emit` still sees them.
- Framing decision, in order: a status that forbids content (1xx, 204,
  304) frames an empty body; otherwise `Transfer-Encoding` containing
  `chunked` selects chunked; otherwise `Content-Length` selects a fixed
  length; otherwise the body runs to end of stream.
- `Enter` resumes wherever it parked: chunked parsing keeps its phase
  (`Size`, `SizeCR`, `Data`, `DataCR`, `DataCRLF`, `LastCR`, `LastCRLF`)
  and remaining counts across entries. `MORE_DATA` parks; `PopStep()` runs
  on every terminal path.
- `Emit` pushes a `BodyNode` holding the collected body text. An empty
  body emits only when the parse is final (base `Leave` rule for
  zero-length successes).

## Decisions

- A `Content-Length` body truncated at end of stream is a FAILURE, not a
  short success: the message lies about its length and the caller must
  not see a partial body as complete.
- Chunk extensions and the trailer section after the last chunk are not
  parsed; a chunked body ends at the CRLF following the last-chunk line.
- `Fail` is not overridden: `Prepare` pushes no nodes of its own, so the
  base empty `Fail` is correct and `UnwindNodes` in `response::Fail`
  discards the whole response.
