# obexresponse.h — struct ObExResponse

The response model a handler fills. Namespace `qor::components::protocols::obex`.

## Contract

- A plain value type with no dependency on the JSON model.
- `responseCode` is the status in the low seven bits and defaults to Success, so a
  handler that only fills headers or body still answers successfully. The filter sets
  the Final bit when the packet is emitted; a handler never sets it.
- `headers` describe the object and `body` is the inline object payload. A non-empty
  body makes the filter stream the response across pumps rather than emit it in one
  packet; an empty body is emitted as a single final packet.

## Members

`responseCode`, `headers`, `body`.