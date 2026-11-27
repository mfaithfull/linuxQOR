# reasonphrase

`src/components/protocols/http/reasonphrase.h`

## Intent

`HTTPReasonPhrase(statusCode)` maps an HTTP status code to the default
reason phrase registered for it, so components that build a status-line can
fill in the phrase the caller left unspecified. It is header-only and free
of any module linkage so every HTTP component (and code outside the
`qor_http` module) can use it without pulling in `HTTPProtocol`, which is
not currently part of the built library.

## Contract

- The table holds the canonical phrases of RFC 9110 section 15 plus the
  registrations RFC 9110 references (102, 207, 208, 226, 308, 421-426, 428,
  429, 431, 451, 506-508, 510, 511).
- For a code with no registered default phrase, including extension codes,
  it returns an empty string. Callers must treat empty as "no phrase": the
  RFC 9112 section 4.1 status-line then omits the SP that would precede the
  phrase.
- The mapping is pure and stateless; it never logs, throws or allocates a
  non-empty result for unknown codes.

## Decisions

- Phrases follow the current RFC 9110 registrations rather than older
  aliases (e.g. 413 "Content Too Large", 408 "Request Timeout"), because
  the phrase is only a human-readable default and the current registration
  is the one a modern client may expect.
- `HTTPProtocol::GetReasonPhrase` delegates here so there is a single table;
  the protocol class remains the pipeline-facing surface.
