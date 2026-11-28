Strong fits

Protocol	Why it fits
Redis (RESP)	Trivial grammar (arrays/bulk strings, CRLF-delimited), native keep-alive, rediss:// = existing TlsConfig path. Probably the cheapest real protocol to prove the seam.

JSON-RPC over TCP — i.e. finish qor_jip	It's already the half-built attempt (echo skeleton, parser layer deleted mid-move, //TODO: replaced with the proper JSON Object). The parser/generator symmetry section in systemPatterns.md plus the ref-counted JSON model is exactly what it needs; length-prefixed framing replaces echo's "end of data = end of message" flaw.

MQTT	Binary but simple: fixed header + variable-byte length = a handful of parser states; CONNECT/SUBSCRIBE maps to an HTTPRequest-shaped model; its Keep-Alive concept maps directly onto the KeepAlive() hook; ALPN already negotiated.

Modbus TCP	MBAP header + PDU is a textbook length-prefixed binary grammar; request/response per pump matches NetworkSession::running exactly.

Memcached text protocol	Line-delimited commands, trivial grammar, stateless like echo but with real framing.

IRC / NNTP / whois / finger	Line-based text, near-trivial grammars; good test beds for server-initiated lines.

WebSocket	Best implemented as a pipeline decorator exactly like SecureSocketConnector decorates SocketConnector (systemPatterns.md): HTTP filter handles the upgrade handshake, a frame filter does masking/framing below it.

Fits with one infrastructure wrinkle

SMTP / POP3 / IMAP — line grammars fit, but the server speaks first (greeting before any request). NetworkSession::running pumps client-first exchanges; needs a "send-first" session variant or a filter that emits on connected.

FTP control — fits; the separate data connection must be created as application glue outside the session.

PostgreSQL / MySQL — length-prefixed binary messages fit, but the startup/capability handshake needs pre-session states in the filter before normal pumping starts.

Poor fits without generalizing the infrastructure

UDP/datagram (CoAP, DNS, NTP, SNMP) — Protocol already declares family/type/protocol, but NetworkServer's bind/listen/accept and NetworkSession assume a connected stream. Needs a datagram connector and a per-peer session map.

Multiplexed streams (HTTP/2, gRPC, AMQP, SSH) — one filter per connection and one request per pump can't model interleaved streams; needs per-stream filter instances inside one session.

Push-heavy persistent (XMPP, IMAP IDLE) — the session pumps one exchange at a time; server-initiated push needs a different session loop.

Caveats from the wiki worth fixing before adding protocol #3
qor_netclient stores the protocol but never hands it to any pipeline (netclient.cpp:60-67) — client-side "plug in a protocol" is currently caller glue, not enforced.
NetworkServer::accept has no re-arm or quit path (netserver.cpp:100,144), backlog hardcoded to 2.

qor_jip is unconfigured and unbuildable (missing parser TUs, echo-header graft) — if you want a second protocol as a seam test, finishing it doubles as cleanup of a declared-but-never-built target.