# uripath.h / uripath.cpp — class URIPath

Static path algorithms from RFC 3986.

## Contract

- `RemoveDotSegments`: RFC 3986 5.2.4 remove_dot_segments.
- `Merge`: RFC 3986 5.2.3 merge (base authority + empty base path -> "/" + ref).
- `IsValid(path, hasAuthority)`: pchar + "/" characters only (pct-encodings must
  be well-formed); with authority a non-empty path must start with `/`; without
  authority the path must not start with `//` and its first segment must not
  contain `:` (RFC 3986 4.2).
- `IsAbsolute`: path starts with `/`.
