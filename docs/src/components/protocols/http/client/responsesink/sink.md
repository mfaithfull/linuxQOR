# client/responsesink/sink

`HTTPSink` is the pull-mode pipeline sink that receives an HTTP response as
bytes and turns it into a complete `HTTPResponse`.

## Contract

- The sink owns a 65536-item `PODBuffer<uint32_t>` and a `data::Parser`
  whose initial step is the `response` state. `WriteBytes` widens incoming
  bytes to code points, feeds them to the buffer and calls `Parse()` after
  each fill; the grammar runs on code points, the pipeline runs on bytes.
  If the parse is not complete after `Parse()`, it calls `DrainParse()` so
  steps that need no octets (a `Content-Length: 0` or forbidden body) can
  finish without waiting for more data, as the server's service filter does.
- Once the parse completes (`Parser::IsComplete()`), the `ResponseNode` is
   popped and its `HTTPResponse` kept; `GetResponse()` returns it and
   `IsComplete()` reports completion. Further writes are accepted and
   discarded so the pipeline can drain.
- On extraction `ApplyKeepAlive()` derives the response's persistence from
   the parsed version and `Connection` header, mirroring the server filter's
   RFC 9112 section 9.6.1.1 decision (1.1 persists unless either side says
   close; 1.0 persists only if the client asked) and calls
   `HTTPResponse::SetKeepAlive`. The grammar parses `Connection` only as a
   header, so without this the member would keep its default and the facade
   (which drops the socket on `!KeepAlive()`) could not see the server's
   intent.
- The base `Sink::Write` stops pushing when the source reports end of
  stream, so the sink overrides `Write`: after the base call, if the
  buffer has EOS and the parse is not done, it runs `FinalParse()` and
  extracts the response. A stream that ends without completing the
  message (e.g. truncated `Content-Length`) leaves `GetResponse()` null.
- The parser is never re-entered after completion; `Parse()` on an empty
  step stack is an error, so `m_parseDone` guards every entry.
- `IsInError()` reports a failed parse: either the parser raised an
  exception, or the parse completed without ever yielding a `ResponseNode`
  (a truncated `Content-Length` body fails its framing in the final parse
  and pops without emitting). `m_haveResponse` tracks the extraction.
- `Reset()` re-arms the sink for the next response on a kept-alive
  connection (D65): it clears `m_parseDone`, installs a fresh
  `HTTPResponse`, resets the code-point context (buffer counters and EOS)
  and the parser, and sets a new `response` initial step, mirroring the
  server service filter's re-arm.

## Decisions

- The sink, not the parser context, owns the code-point buffer because the
  pipeline buffer is byte-sized and the grammar is code-point-sized.
- Completion is detected from the parser, not from EOS: a `Content-Length`
  response is complete as soon as its body octets arrive, before the
  connection closes.
