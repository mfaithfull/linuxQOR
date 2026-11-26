# uri.h / uri.cpp — class URI

The immutable URI value object for `qor_uri`. Namespace `qor::components::protocols`.

## Contract

- Construction is from parts only (via `URIBuilder`) or by resolving a reference
  against a base URI (RFC 3986 5.2.2). String parsing is out of scope: the parser
  prototype lives in `src/components/protocols/http/server/requestparser/uri`.
- Stored parts are normalized at build time: scheme lowercased, host validated and
  lowercased (brackets stripped from IPv6/IPvFuture), dot segments removed from the
  path, each part percent-escaped in `SafeUnescaped` form (valid `%XX` preserved,
  invalid characters encoded).
- `ToString(URIFormat)` and `GetComponents(URIComponents, URIFormat)` emit every
  valid string form: absolute, network-path (`//host/...`), origin-form (`/p?q`),
  scheme-and-server, authority, and single components. The default port for a known
  scheme is omitted unless the `Strong*` component flags are requested.
- `URIFormat` semantics: `UriEscaped` outputs stored (escaped) parts; `Unescaped`
  decodes all percent-encodings; `SafeUnescaped` decodes all except encodings of
  characters reserved in that component (and `%`).
- Kind conversion: absolute -> relative via `MakeRelativeUri`/`MakeRelative`
  (no-op returning `*this` when `base.IsBaseOf(*this)` is false); relative ->
  absolute via the two-argument ctor.
- `Equals`/`operator==` follow RFC 3986 6.2.1 syntax-based equivalence:
  case-insensitive scheme/host, default-port normalization, empty path == "/"
  when authority present; userinfo is not compared (matches .NET `System.Uri`).
- `IsBaseOf` requires both absolute, same scheme/host/effective port, and path
  prefix at a segment boundary.
- Invalid construction (bad scheme, port outside -1..65535, invalid host, path
  illegal for the URI form) throws `std::invalid_argument`; resolving against a
  non-absolute base throws `std::logic_error`.

## Members

`m_scheme`, `m_userInfo`, `m_host` (URIHost), `m_port` (-1 = absent), `m_path`,
`m_query`, `m_fragment`, `m_kind`, `m_hasAuthority` (distinguishes `file:///` from
`file:/`). Default ctor is private; `URIBuilder` is a friend.
