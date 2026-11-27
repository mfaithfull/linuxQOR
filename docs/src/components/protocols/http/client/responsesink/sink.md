# client/responsesink/sink

`HTTPSink` is the pull-mode pipeline sink that receives an HTTP response as
bytes and turns it into a complete `HTTPResponse`.

## Contract

- The sink owns a 65536-item `PODBuffer<uint32_t>` and a `data::Parser`
  whose initial step is the `response` state. `WriteBytes` widens incoming
  bytes to code points, feeds them to the buffer and calls `Parse()` after
  each fill; the grammar runs on code points, the pipeline runs on bytes.
- Once the parse completes (`Parser::IsComplete()`), the `ResponseNode` is
  popped and its `HTTPResponse` kept; `GetResponse()` returns it and
  `IsComplete()` reports completion. Further writes are accepted and
  discarded so the pipeline can drain.
- The base `Sink::Write` stops pushing when the source reports end of
  stream, so the sink overrides `Write`: after the base call, if the
  buffer has EOS and the parse is not done, it runs `FinalParse()` and
  extracts the response. A stream that ends without completing the
  message (e.g. truncated `Content-Length`) leaves `GetResponse()` null.
- The parser is never re-entered after completion; `Parse()` on an empty
  step stack is an error, so `m_parseDone` guards every entry.

## Decisions

- The sink, not the parser context, owns the code-point buffer because the
  pipeline buffer is byte-sized and the grammar is code-point-sized.
- Completion is detected from the parser, not from EOS: a `Content-Length`
  response is complete as soon as its body octets arrive, before the
  connection closes.
