# HTTPBodySource

`src/components/protocols/http/response/bodysource.h`
`src/components/protocols/http/response/bodysource.cpp`

## Intent

A response body that lives outside the response object: a file on disk plus
the size declared for `Content-Length`. Handlers attach one to an
`HTTPResponse` instead of copying bytes into `SetBody`, and the response
generator streams the file through the sink window in budget-sized chunks
across generator re-runs (D76), so file size is not bounded by the filter
buffer.

## Contract

- Constructed with a filesystem path and the size to declare. The size must
  match the file the generator will stream, because the `Content-Length`
  header is emitted before streaming begins.
- `GetPath()` is the file the generator opens; `GetSize()` is the declared
  length.
- Set on a response through `HTTPResponse::SetBodySource`;
  `HasBodySource`/`GetBodySource` expose it, and `GetContentLength()` reports
  the source size when one is set.
- The generator state `ResponseGenBodySource` (see
  `../../server/responsegenerator/state.md`) opens the file lazily, writes
  up to the context's free space per `Enter`, and pops itself when the
  declared size is written or the stream errors.

## Assumptions of callers

- The file exists and is readable when the generator runs; a miss mid-stream
  truncates the response - the handler checked readability at `Handle` time.
- The handler declares the size at `Handle` time; changing the file between
  then and streaming produces a length mismatch the generator cannot fix.

## Decisions

- Published from `qor_http` (not the handlers component) because the response
  model and generator consume it; plugins only produce it (D76).
- A plain class, not a polymorphic source abstraction: one concrete
  file-backed body is what the seam needs; a stream-injecting variant would
  be speculative.
