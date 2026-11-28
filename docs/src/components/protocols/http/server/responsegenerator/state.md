# responsegenerator/state

The `ResponseGen*` states are the workflow state tree `HTTPResponseGenerator`
walks to write one RFC 9112 response message. They read the `HTTPResponse`
through the generator at `Enter` time, so the response must not change while
a run is in progress.

## Contract

The state tree implements the RFC 9112 message grammar:

```
http-response   = status-line *( header-field CRLF ) CRLF [ message-body ]
status-line     = HTTP-version SP status-code [ SP reason-phrase ] CRLF
header-field    = field-name ":" OWS field-value OWS CRLF
message-body    = *( chunk-size CRLF chunk-data CRLF ) last-chunk [ trailer-section ] CRLF
                  / body-octets when the length is Content-Length
trailer-section = *( field-name ":" OWS field-value OWS CRLF )
```

- `ResponseGenInitial` composes the message: status-line, header section,
  body. It is the generator's initial state.
- `ResponseGenStatusLine` writes `HTTP-version SP status-code
  [ SP reason-phrase ] CRLF`. `ResponseGenVersion` renders
  `HTTP/major.minor`; `ResponseGenStatusCode` renders the decimal status
  code; `ResponseGenReasonPhrase` renders the caller's phrase, else the
  default from `HTTPReasonPhrase`, and emits the SP together with the
  phrase so an empty phrase leaves no trailing SP.
- `ResponseGenHeaders` writes the header section closed by an empty line.
  `ResponseGenRequiredHeaders` emits the framing fields the response left
  implicit (Date, Content-Length or Transfer-Encoding, and the Connection
  field) before `ResponseGenGeneralHeaders` emits the caller's own fields.
- `ResponseGenHeader` and `ResponseGenTrailer` each write one
  `field-name ":" SP field-value CRLF` line.
- `ResponseGenBody` writes the content. For responses that must not carry
  content (1xx, 204, 304) it writes nothing. Under chunked coding (declared
  or forced by present trailers) it writes the whole body as one chunk, the
  zero-sized last chunk, and the trailer section with its closing empty line
  when trailers exist; an empty body under chunked coding is just the last
  chunk. Otherwise it writes the body octets verbatim.
- `ResponseGenChar`, `ResponseGenString` and `ResponseGenCRLF` are the octet
  leaves; they emit one octet per `Enter` so the run can be interrupted at
  any octet when the output space fills.
- `IsChunkedTransferEncoding` reports whether the caller declared a chunked
  transfer coding; `RequiresDate` reports the RFC 9110 section 6.6.1 status
  classes an origin server with a clock must date; `IMFFixDate` renders the
  current time in the IMF-fixdate form of RFC 9110 section 5.6.7.

## Decisions

- One SP after the colon is the generator's choice of OWS; leading/trailing
  whitespace in values is not trimmed, the caller owns field values.
- Date is added only for 2xx, 3xx and 4xx: RFC 9110 section 6.6.1 makes it a
  MUST for those classes and only a MAY for 1xx and 5xx, so the generator
  does not invent a clock reading for the classes where it is optional.
- `Content-Length` is added only for a non-empty body and only when the
  caller declared neither `Content-Length` nor `Transfer-Encoding`, mirroring
  the request side and leaving the caller free to send an explicit
  `Content-Length: 0` or its own framing.
- Chunked framing is suppressed entirely for responses that cannot carry
  content, even when the caller stored trailers: RFC 9112 section 6.1
  forbids a chunked coding there, so the stored trailers are dropped rather
  than made illegal.
- Trailers present without `Transfer-Encoding` force chunked framing rather
  than dropping the trailers, because silently losing them would make the
  stream lie about the message.
- The `Connection` field follows RFC 9112 section 9.6.1.1 defaults: `close`
  whenever `HTTPResponse::KeepAlive()` is false, `keep-alive` only for a
  persistent HTTP/1.0 response, and omitted for a persistent HTTP/1.1 one.
  A caller-supplied `Connection` field is never overwritten.
- The reason phrase and its preceding SP are emitted as one unit so an
  unknown status code with no default phrase produces a status-line with no
  trailing SP, which RFC 9112 section 4.1 permits.
- `Workflow::PopState` resumes the new stack top, which may be a preceding
  sibling rather than a child. Every composite state here whose `Resume` pops
  itself guards on `m_EnteredAtLeastOnce`, otherwise a sibling's pop kills it
  before its `Enter` ever runs and its output is silently lost. States that
  always replace or pop themselves from `Enter` (`ResponseGenStatusCode`,
  `ResponseGenReasonPhrase`, and the always-pushed composites) need no
  guard.
