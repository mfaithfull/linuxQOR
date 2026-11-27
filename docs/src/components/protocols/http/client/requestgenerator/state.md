# requestgenerator/state

The `RequestGen*` states are the workflow state tree `HTTPRequestGenerator`
walks to write one RFC 9112 request message. They read the `HTTPRequest`
through the generator at `Enter` time, so the request must not change while
a run is in progress.

## Contract

The state tree implements the RFC 9112 message grammar:

```
http-request    = request-line *( header-field CRLF ) CRLF [ message-body ]
request-line    = method SP request-target SP HTTP-version CRLF
request-target  = origin-form / absolute-form / authority-form / asterisk-form
header-field    = field-name ":" OWS field-value OWS CRLF
message-body    = *( chunk-size CRLF chunk-data CRLF ) last-chunk [ trailer-section ] CRLF
                  / body-octets when the length is Content-Length
trailer-section = *( field-name ":" OWS field-value OWS CRLF )
```

- `RequestGenInitial` composes the message: request-line, header section,
  body. It is the generator's initial state.
- `RequestGenLine` writes `method SP request-target SP HTTP-version CRLF`.
  `RequestGenRequestTarget` renders whichever RFC 9110 request-target form
  the request selected; `RequestGenMethod` and `RequestGenVersion` render
  the method and `HTTP/major.minor`.
- `RequestGenHeaders` writes the header section closed by an empty line.
  `RequestGenRequiredHeaders` emits the framing fields the request left
  implicit (Host, Content-Length or Transfer-Encoding) before
  `RequestGenGeneralHeaders` emits the caller's own fields.
- `RequestGenHeader` and `RequestGenTrailer` each write one
  `field-name ":" SP field-value CRLF` line.
- `RequestGenBody` writes the body. Under chunked coding (declared or forced
  by present trailers) it writes the whole body as one chunk, the zero-sized
  last chunk, and the trailer section with its closing empty line when
  trailers exist; an empty body under chunked coding is just the last chunk.
  Otherwise it writes the body octets verbatim.
- `RequestGenChar`, `RequestGenString` and `RequestGenCRLF` are the octet
  leaves; they emit one octet per `Enter` so the run can be interrupted at
  any octet when the output space fills.

## Decisions

- One SP after the colon is the generator's choice of OWS; leading/trailing
  whitespace in values is not trimmed, the caller owns field values.
- A single chunk for the whole body keeps the state tree simple; streaming
  content providers are a future concern and would replace `RequestGenBody`
  internals without changing the message contract.
- Trailers present without `Transfer-Encoding` force chunked framing rather
  than dropping the trailers, because silently losing them would make the
  stream lie about the message.
- `Workflow::PopState` resumes the new stack top, which may be a preceding
  sibling rather than a child. Every composite state here whose `Resume` pops
  itself guards on `m_EnteredAtLeastOnce`, otherwise a sibling's pop kills it
  before its `Enter` ever runs and its output is silently lost.
