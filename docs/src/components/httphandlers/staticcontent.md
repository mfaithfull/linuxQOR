# StaticContentHandler

`src/components/httphandlers/staticcontent.h`
`src/components/httphandlers/staticcontent.cpp`

## Intent

The exemplar plugin for the handler registration seam: maps a URL path under
its mount prefix to a file under a configured filesystem root and answers
with the file as a streamed response body-source (D74).

## Contract

- Constructed with a URL mount prefix (e.g. `/` or `/static`) and a
  filesystem root path. Register it for `GET`.
- `Handle` strips the mount prefix; a mount not ending in `/` must match at a
  `/` boundary (`/static` never claims `/staticx`). The remainder is
  `%xx`-decoded.
- Rejected with 404: any `..` segment, a backslash, a `:` (drive-absolute),
  or a leading `//` (UNC) in the decoded remainder.
- The remainder is joined onto the root segment by segment; a directory
  resolves to its `index.html`; a hit answers 200 with the extension's
  `Content-Type` (file-static table in the `.cpp`, `application/octet-stream`
  default) and an `HTTPBodySource` carrying the path and the
  `std::filesystem` size; a miss answers 404.
- No whole-file read: the bytes are streamed by the response generator
  (D76), so served size is not bounded by the filter buffer.

## Assumptions of callers

- The filter already applied keep-alive, version echo and logging; the
  handler only fills the response (D73).
- The root directory exists and is stable for the server's lifetime; the
  handler resolves paths per request and does not cache.

## Decisions

- Lives in `qor_httphandlers`, which links `qor_http`; the protocol never
  depends on it (P1).
- The MIME table is a file-static lookup inside `staticcontent.cpp`, not a
  separate class (node decision).
- GET-only registration is the caller's choice, not enforced by the class:
  the handler answers whatever request it is given; the registry's verb set
  produces the 405 for other verbs.
