# qor_uri status

Implemented 26 Nov 2026: construction from parts (URIBuilder), RFC 3986
normalization, all string formats via ToString/GetComponents, kind conversion
(resolve + MakeRelativeUri), equality/hashing. 26 assertions green in
QORTestURI (run from cmakebuild/test/uri/Debug).

Not done:
- String parsing (stays in qor_http requestparser/uri until extracted).
- URICreationOptions unused; IDN/normalized-host beyond lowercase.
- docs/wiki/modules/qor_uri.md still describes the old empty shell and needs
  re-verification.
