# uriescape.h / uriescape.cpp — class URIEscaper

Static percent-encoding utilities (RFC 3986 section 2).

## Contract

- `Escape(text, format)`: conservative escaping — only unreserved characters
  (`ALPHA DIGIT - . _ ~`) pass through in `UriEscaped`/`SafeUnescaped`;
  `Unescaped` returns the text unchanged.
- `EscapeComponent(text, format, role)`: component-aware escaping; the component's
  allowed delimiters pass through (userinfo `:`, path `:@/`, query/fragment `:@/?`,
  host none; sub-delims always allowed). In `SafeUnescaped` existing valid `%XX`
  triplets are preserved; in `UriEscaped` every `%` is re-encoded.
- `Unescape`: decodes all valid `%XX`; leaves malformed sequences untouched.
- `HexEscape` emits uppercase `%XX`; `HexUnescape`/`IsHexEncoding` validate and
  decode at an index.
- `IsReserved`: RFC 3986 gen-delims + sub-delims.
