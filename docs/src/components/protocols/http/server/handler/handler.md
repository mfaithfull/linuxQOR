# IHTTPHandler

`src/components/protocols/http/server/handler/handler.h`

## Intent

The plug-in seam of the server-side HTTP protocol: one request handler bound to
a path mount and a verb set in the `HTTPHandlerRegistry` (see
`handlerregistry.md`). It lets an application extend `examples/advanced/httpserver`
style servers with its own path/verb behaviour without touching `HTTPFilter`.

## Contract

- `Handle(ref_of<HTTPRequest>::type, ref_of<HTTPResponse>::type)` fills status,
  headers and body on the response object the filter has already created and
  will generate. It returns nothing; the response object is the result.
- Handlers never touch the pipeline, the socket, keep-alive negotiation, version
  echo, logging or response generation - those stay in the filter (D73).
- Large bodies are not copied into the response: a handler attaches a body
  source with `HTTPResponse::SetBodySource` and the response generator streams
  it (D76).
- Concrete handlers are built with `new_ref` and held in
  `ref_of<IHTTPHandler>::type`; the interface carries a virtual destructor so
  the base reference releases the concrete object.
- A handler may be called concurrently from several per-connection filters: the
  same handler instance is shared through the registry ref, so handlers must be
  stateless or thread-safe apart from their constructor configuration.

## Assumptions of callers

- The filter has decided keep-alive and set the response version before calling
  `Handle`; the handler must not undo that.
- The registry has already matched the request path and verb before calling
  `Handle`; a handler may assume the request belongs to its mount.

## Decisions

- Published from `qor_http` (D70): plugin components such as
  `qor_httphandlers` link `qor_http`, never the reverse.
- The request is passed by reference rather than a narrower view because the
  handler contract (D73) is exactly "fill the filter's response from the
  request"; nothing smaller carries the headers and query a handler needs.
