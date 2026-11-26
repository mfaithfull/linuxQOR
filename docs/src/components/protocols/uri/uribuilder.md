# uribuilder.h / uribuilder.cpp — class URIBuilder

Fluent builder that validates and normalizes parts into a `URI`.

## Contract

- Setters take parts in already-escaped form; valid `%XX` sequences are preserved
  and invalid characters are percent-encoded at `Build()` time.
- `SetHost`, `SetUserInfo` or `SetPort` mark the URI as having an authority even
  when the value is empty (so `file:///` is expressible).
- `Build()` rules (RFC 3986):
  - non-empty scheme must match `ALPHA *( ALPHA / DIGIT / "+" / "-" / "." )`;
  - port must be -1 (absent) or 0..65535;
  - host validated by `URIHost::Set`;
  - with authority, non-empty path must start with `/`;
  - without authority, path must not start with `//` and its first segment must
    not contain `:` (RFC 3986 4.2);
  - path dot segments removed.
- Kind: scheme present -> `Absolute`, otherwise `Relative`.
- Violations throw `std::invalid_argument`.
