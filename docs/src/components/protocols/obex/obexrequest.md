# obexrequest.h — struct ObExRequest

The parsed request model for `qor_obex`. Namespace
`qor::components::protocols::obex`.

## Contract

- A plain value type with no dependency on the JSON model; the filter fills it and
  the handler reads it.
- `opcode` holds the operation only — the low six bits with the Final bit and the
  reserved bits stripped — so a handler never has to mask.
- `headers` are the packet's non-body headers in arrival order. Body and End-of-Body
  payload is not repeated in `headers`; it is concatenated into `bodyChunk`.
- `bodyChunk` is this packet's object payload, not necessarily the whole object: a
  PUT split across packets is reassembled by the filter before the handler sees it.
- The accessors resolve the well-known headers and return empty or zero when absent,
  so a handler need not test for their presence.

## Members

`opcode`, `final`, `headers`, `bodyChunk`.