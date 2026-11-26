# urihost.h / urihost.cpp — class URIHost

Validated, normalized host component (RFC 3986 3.2.2).

## Contract

- `Set(text)` classifies and stores; throws `std::invalid_argument` on invalid
  non-empty input. Bracketed form `[...]` accepted for IPv6/IPvFuture; brackets
  are stripped from `GetText()` and re-added by `ToString()`.
- Accepted forms: IPv4literal (RFC dec-octet grammar, no leading zeros), IPv6
  (full `::` compression plus embedded IPv4 in final position only), IPvFuture
  (`v<hex>.<vchars>`), reg-name (unreserved / pct-encoded / sub-delims).
- Normalization: lowercase for reg-name, IPv6 hex and IPvFuture; IPv4 kept as-is.
- `GetType()`: `IPV4`, `IPv6`, `IPvFuture`, `Dns` (reg-name with a dot), `Basic`
  (reg-name without a dot), `Unknown` (empty).
- `CheckHostName` is the non-throwing classifier.
- `IsLoopback()`: IPv4 in 127/8, IPv6 `::1`, or reg-name `localhost`.
