# HTTPResponse

`src/components/protocols/http/response/response.h`

## Intent

An in-memory representation of an HTTP response message as defined by RFC 9110 section 6:
an HTTP version, a status code, an optional reason phrase, zero or more header fields,
optional trailer fields, and optional content. It carries no wire-format knowledge:
parsing a response from a stream and generating one to a stream are the jobs of the
response parser and response generator respectively; this class is the data those
components exchange.

## Contract

- A default-constructed response has no valid status. `GetStatus` returns 0 until
  `SetStatus` accepts a code, and `IsStatusSet` reports validity. A response with no
  status is incomplete; consumers must check before generating output.
- `SetStatus` accepts only the RFC 9110 status-code range (100-599). It returns false
  and leaves the previous value unchanged when rejected, so callers can detect failure;
  a warning is also logged.
- The reason phrase is optional data. When it is empty, the response generator falls
  back to the default phrase for the status code from `HTTPReasonPhrase`
  (`src/components/protocols/http/reasonphrase.h`); when it is set, that exact phrase
  is what the response represents and generation must use it verbatim. RFC 9110
  deprecates the reason phrase for HTTP/3 but it remains part of the HTTP/1 status line.
- `CanHaveBody` encodes RFC 9110 section 6.4.1: 1xx, 204 and 304 responses must not
  include content. `SetBody` warns when content is attached to such a response but
  does not discard it; enforcing the wire rules at generation time remains the
  generator's responsibility. `GetContentLength` reports 0 for responses that must
  not carry content, so it can seed a Content-Length field safely.
- Header and trailer fields are stored case-insensitively and may repeat, matching
  RFC 9110 section 10.1 and section 5.5. Trailer fields correspond to RFC 9110
  section 6.5 and are only meaningful for responses whose content uses a chunked
  transfer coding; this class stores them but does not validate that context.
- `SetValue`/`GetValue` hold the raw response text captured by the client response
  parser before it is decomposed into the structured members. They are a parsing
  artifact, not part of the logical response, and generators must not emit them.

## Assumptions of callers

- Callers set a valid status before handing a response to the generator.
- Callers keep header, trailer and body data consistent with the status code; the
  class warns rather than refuses so that partially-built responses remain
  inspectable.

## Decisions

- The class is header-only and exported with the module interface marker so it can
  cross the `qor_http` module boundary like `HTTPRequest`.
- Validation failures warn instead of throwing, following the codebase's flyer
  logging style; the bool return of `SetStatus` is the machine-detectable signal.
