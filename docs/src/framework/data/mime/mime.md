# mime.h — qor::mime::MIMERecognizerFilter, qor::mime::MIMEType

## Contract

The filter is a pass-through pipeline element: the octets that arrive at the sink are
exactly the octets that left the source. Inspection never consumes the source — the
signature capture gives its reservation back to the buffer — and never rewrites,
reorders or resizes the stream.

Recognition is a decision about the leading octets only. The filter captures at most
`SIGNATURE_WINDOW_BYTES` leading octets into its own window; beyond that window the
stream is never examined. A stream shorter than the window stays `Unresolved` until
the octets that decide it arrive: a partial window is never treated as evidence that
a stream carries no signature.

Once the window is full the recognizer is total: every stream ends with a type and a
non-empty registered name. `GetTypeName()` returns the registered IANA name for every
type the enum can report, and the empty string exactly when the type is `Unresolved`.
The enum and the name table are complete together; adding a detector for an enum value
never requires touching the name table.

Classification is deterministic and independent of how the stream was chunked: the
window accumulates across pumped chunks, and the guards are evaluated in one fixed
order, most definite signature first (binary magics, then markup and container
markers, then source-file markers, then YAML, then the plain-text default, then the
octet-stream fallback). Each guard asks only for the octets its own signature needs,
so a short signature can decide before the window is full.

`Reset()` discards the detected type and the captured window completely, so one filter
instance may serve many streams; re-wiring between streams is done through the
filter's own `SetSource`/`SetSink`.

`TransferOctets` reports in `unitsTransferred` the number of units the sink buffer
ends up holding, which may differ from the raw count when the sink buffer is an
InlineFilter that changes the width of the stream (e.g. base64 encode). The caller
must ask the sink for that count, not the raw one.

## Decisions

- Recognition lives in the non-consuming `Inspect()` hook rather than in the pump
  hooks, so it re-evaluates on every chunk and works in both flow modes.
- Text types have no magic numbers, so they are recognised by leading-text
  heuristics, deliberately narrow so they cannot fire on a stream a stronger guard
  above them claims. Case folding is applied only where the format is
  case-insensitive (HTML markup); case-sensitive formats (JavaScript, YAML) use
  plain octet compares.
- YAML (`application/yaml`, RFC 9512) has no magic number — the registration records
  Magic number(s): N/A. The content-based signatures used are the two the YAML
  specification itself defines at the head of a stream: the document start marker
  (three hyphens followed by whitespace or a line break) and the `%YAML` version
  directive. The `.yaml`/`.yml` file-extension heuristic from the registration is
  deliberately not part of this module: a stream filter never sees a filename, so
  extension-to-type mapping is application glue, not recognizer behaviour.
- Well-formed UTF-8 is not validated here; that belongs to the Unicode layer, which
  this framework-layer module must not depend on. A window of printable octets is
  text for the purposes of this recognizer.
