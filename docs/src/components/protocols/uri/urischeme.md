# urischeme.h / urischeme.cpp — class URIScheme

Static scheme vocabulary and syntax checks (RFC 3986 3.1).

## Contract

- `IsValid`: `ALPHA *( ALPHA / DIGIT / "+" / "-" / "." )`.
- `Equals`: case-insensitive; `Normalize`: lowercase.
- `DefaultPort`: table for the `UriScheme*` constants in `urivocabulary.h`
  (http 80, https 443, ftp 21, ftps 990, gopher 70, ws 80, wss 443, news/nntp 119,
  ssh/sftp 22, telnet 23); -1 for unknown or portless schemes (file, mailto,
  net.pipe, net.tcp).
