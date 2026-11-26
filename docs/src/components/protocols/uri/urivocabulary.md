# urivocabulary.h

Header-only shared vocabulary for `qor_uri`. No functions with bodies except the
inline flag operators.

## Contents

- `URIKind` (Indeterminate/Absolute/Relative), `URIFormat`
  (UriEscaped/Unescaped/SafeUnescaped), `URIHostNameType`
  (Unknown/Basic/Dns/IPV4/IPv6/IPvFuture), `URIComponentRole`
  (UserInfo/Host/Path/Query/Fragment).
- `URIComponents` bit flags mirroring the .NET `UriComponents` values used by
  `URI::GetComponents`, with `operator|`, `operator&` and `has_component`.
- `URICreationOptions` — reserved for the future parser; unused while parsing
  lives in qor_http.
- `UriScheme*` / `UriSchemeDelimiter` string constants.
