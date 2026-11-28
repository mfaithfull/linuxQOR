# TlsConfig

Copyable TLS endpoint settings, constructor-injected by whoever creates a
`SecureSocket`. Plain data only: the OpenSSL context is built from it inside
the TLS layer, and no OpenSSL types cross this header.

## Contract

- A certificate or key member holding PEM text (containing `-----BEGIN`) is
  used inline; any other value is taken as the path of a PEM file.
- `m_certificateChain`/`m_privateKey`/`m_privateKeyPassphrase` apply to the
  server end; `m_verifyMode` applies to the client end. A config carrying both
  is valid but each end reads only its own fields.
- `m_alpnProtocols` is the advertised (client) / selectable (server) protocol
  list in preference order; the default advertises `http/1.1`.
- `m_minVersion` is a lower bound on negotiation, not a target.
- The config is copied into the socket at construction; the server workflow
  owns the server-side copy and it must outlive the socket's ALPN callback.

## Assumptions

- Loading a server config with missing or unreadable material fails socket
  construction, not first use.
