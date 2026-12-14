---
Type: WikiPage
PageType: module
Title: "qor_socketconnector"
Target: qor_socketconnector
Status: current
LastVerified: 2026-12-14
Claims: 25
Summary: "The one connector with real consumers: judge-green dll, used by netclient, netserver and twelve examples; the Connector doubles as Plug and ISocket, can adopt an accepted socket, exposes its async session to SocketSource, and a SecureSocketConnector decorator swaps in a handshaked SecureSocket so the pumps only ever see plaintext - but the connect path tries only the first resolved address, silently discards nodelay/v6only/timeout, and the deprecated SocketReader/SocketWriter halves still stub out byte-order conversion."
Anchors:
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector, symbol: qor_socketconnector, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/CMakeLists.txt, symbol: qor_socketconnector, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/CMakeLists.txt, anchor: commit:618630c394eb59bd5545145404cf63ee205f2c24, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/socketconnector.h, symbol: SocketConnector, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/socketconnector.h, symbol: GetSession, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/socketconnector.cpp, symbol: AttemptConnections, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/socketsource.h, symbol: ReadBytesAsync, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/socketwriter.h, symbol: SocketWriter, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/CMakeLists.txt, symbol: add_subdirectory, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/CMakeLists.txt, anchor: commit:65e93f974915d54547becd3c9eb539a71f9a9b64, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/CMakeLists.txt, anchor: commit:e1822f09171874b9215f62ff06ef933be6958fe9, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/securesocketconnector.h, symbol: SecureSocketConnector, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/securesocketconnector.cpp, symbol: SecureAndHandshake, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/CMakeLists.txt, anchor: commit:0e75ca3be4581b043661ee4d42eb3d11cdd06f87, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/socketconnector.cpp, symbol: SocketConnector::SetRecvTimeout, verified: 2026-12-14 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/socketconnector/CMakeLists.txt, anchor: commit:ef852453fdb6f375d32c9e43fa4cfcd6109e23dc, verified: 2026-12-14 }
Sources:
  - hook-618630c394-qor_socketconnector
  - hook-65e93f9749-qor_socketconnector
  - hook-e1822f0917-qor_socketconnector
  - hook-0e75ca3be4-qor_socketconnector
  - hook-ef852453fd-qor_socketconnector
Judges:
  - cmake --build cmakebuild --target qor_socketconnector --parallel 8
---

# qor_socketconnector

The connector family's workhorse: configured at `connectors/CMakeLists.txt:1`,
with the build judge `cmake --build cmakebuild --target qor_socketconnector --parallel 8`,
and the only sibling with consumers - 21
`qor_socketconnector` lines across 17 CMakeLists: twelve example directories
(including `advanced/obexserver` and `advanced/jsonrpcserver`),
plus `qor_netclient` (`src/components/io/network/client/CMakeLists.txt`),
`qor_netserver` (`src/components/io/network/server/CMakeLists.txt`), the
`clients/http` connector, the never-configured ghost `qor_socketclient`
(its `CMakeLists.txt:14`) and the folder's own declaration.
`repo_map.md:106`, `purposes.md:88` and `deps.dot:127` index it;
`FEATURES.md:74` rates it "Stable".

- The class is a hybrid: `SocketConnector : public pipeline::Plug, virtual
   public qor::io::network::ISocket` (`socketconnector.h:18`) in
   `qor::io::network::components` (`:16`) - a pipeline element that also
   exposes the full socket surface (`Bind`/`Listen`/`Accept`/`Connect`/
   `Receive`/`Send`/`Shutdown`... `socketconnector.h:40-64`) over an owned
   `m_Socket` (`:76`) and a stored `m_remoteAddress` (`:77`, accessors `:32-33`).
- The second constructor adopts an already-connected socket and session and
   sets `m_connected = true` directly (`socketconnector.cpp:51-59`) - the
   server-side path: `netserver`'s header-only session pipeline holds one per
   accepted connection (`src/components/io/network/server/sessionpipeline.h:96`).
- The ISocket surface is a thin forwarder, and it grew two members in
   `commit:0e75ca3be4`: `AcceptAsync(ioContext, Address, Socket, CancellationToken&&)`
   forwards the cancellation token straight to the socket
   (`socketconnector.cpp:254-257`), and `SetRecvTimeout(readTimeoutSec,
   readTimeoutuSec)` returns `!m_Socket.IsNull() && m_Socket->SetRecvTimeout(...)`
   (`:284-287`) - the receive-timeout hook `qor_netclient`'s `SetRecvTimeout`
   lands on.
- The connector now hands its async session to the source: `GetSession()` returns
   `m_Session` (`socketconnector.h:36`), and `SocketSource::ReadBytesAsync` awaits
   `m_Connector->AsyncReceive(*m_Connector->GetSession(), ...)`
   (`socketsource.h:21`, `socketsource.cpp:53`).
- A decorator makes the connector TLS: `SecureSocketConnector : public SocketConnector`
   (`securesocketconnector.h:16`) is documented as replacing "the connector's socket with a
   SecureSocket, so the pipeline Sink and Source only ever see plaintext" (`:14-15`);
   `Connect()` runs the base TCP connect then `SecureAndHandshake()`
   (`securesocketconnector.cpp:77-84`), which replaces `m_Socket` with the `SecureSocket`
   and handshakes in the mode the pipeline will use - `sync_wait(HandshakeAsync)` when a
   session is attached, blocking `Handshake()` if not (`:32-53`, mode choice `:44-46`,
   comment `:30-31`); accepted sockets are wrapped in the server role whatever the
   connector was configured with, and a failed accept-side handshake shuts the client and
   returns a null ref (`:55-75`); `Shutdown` forwards to the `SecureSocket`, which sends
   close_notify before the raw shutdown (`:102-107`).
- `AttemptConnections` loops over the `getaddrinfo` results but `return
   m_connected` sits inside the loop body (`socketconnector.cpp:122-135`, the return at
   `:132`), so only the first resolved address is ever tried; the loop shape promises
   fall-through it does not have.
- The address copy is a hardcoded `memcpy(..., 30/*address.address.byte_size*/)`
   (`socketconnector.cpp:128`) - the real size commented out.
- `Configure` stores `tcp_nodelay`, `ipv6_v6only` and `timeout_sec`
   (`socketconnector.cpp:137-148`, the stores at `:145-147`) but `ConnectToAddress` declares all three
   as commented-out parameters - `bool /*tcp_nodelay*/, bool /*ipv6_v6only*/,
   time_t /*timeout_sec*/` (`:150`) - and the `GetAddressInfo` call passes a
   commented `/*timeout_sec*/` (`:193`): the options are kept in members and
   never applied to any socket.
- `ConnectToAddress` returns false outright for `AF_Unix` with
   `//TODO: ConnectUnixSocketToAddress()` (`socketconnector.cpp:152-155`) -
   unix sockets are the pipeconnector's unimplemented job too. For `AF_Bth` it now
   connects directly, bypassing `getaddrinfo`: it reads the service class id from
   `m_remoteAddress.sa.BluetoothAddress.serviceClassId` and the RFCOMM channel from the
   stored address (`:159-184`, `BTHProto_RFCOMM` at `:167`), so a Bluetooth connector
   never resolves a hostname.
- A `ParseBluetoothAddress` helper (`socketconnector.cpp:17-29`, anonymous namespace
   `:14-30`) turns a textual Bluetooth address into the `std::uint64_t` form with
   `strtoull` base 16, stripping `:`, `-` and space separators.
- `SetupHintsForGetAddressInfo` prefers a literal IP over the host name
   (`socketconnector.cpp:98-120`: `AF_Unspecified` + `DontUseHostNameResolution`),
   else takes the configured family and flags verbatim.
- The deprecated half is real code with stubbed intent: `SocketWriter`'s
   `HToN` specializations for 16/32/64-bit return the value unchanged with
   the `htons`/`htonl` calls commented as TODOs
   (`socketwriter.cpp:54-71`), while the template `Write<T>`
   (`socketwriter.h:37-66`) is documented by use as network-order output.
- The same template's copy is wrong in units: `memcpy(space, ...,
   unitsToWrite)` (`socketwriter.h:55`) moves `unitsToWrite` bytes, not
   `unitsToWrite * unitSize`, and its offset arithmetic mixes bytes
   (`unitsWritten * unitSize`) with that unit-count third argument.
- The deprecated halves speak `pipeline::FlowState` since the
   `commit:618630c394` pin: `SocketWriter::Write` and `Write<T>` return
   `FlowState`, the no-buffer and no-sink paths yield `Error`
   (`socketwriter.cpp:51`), and the two `Read` stubs return
   `FlowState::Empty` (`socketwriter.h:82`, `socketreader.cpp:51`) while
   `SocketReader::Read` forwards through (`:46-49`). `Write<T>`'s loop break
   moved from `unitsWrittenAtOnce == 0` to `pipeline::IsTerminal(flowResult)`
   and returns `flowResult` (`socketwriter.h:57-65`); the author's own
   `//TODO: Suspicious - This looks like ti could write duplicate data if it
   loops` sits above the copy (`:53`) - a non-terminal zero-progress write no
   longer breaks the do-while.
- `SocketWriter`'s convenience constructor connects synchronously in-body
   and discards the `bool` from `ConnectToAddress` (`socketwriter.cpp:24`) -
   a failed connect still yields a constructed writer.
- Deprecation is documented and narrow: `purpose.md` (8 lines, tracked at
   `repo_map.md:157`) and `purposes.md:88` mark SocketReader/SocketWriter
   DEPRECATED, and outside the folder they are referenced only by the ghost
   `qor_socketclient` (`socketclient.h:50-51,127,192-194`,
   `socketclient.cpp:38,153`) - SocketConnector itself carries all the other
   external hits.
- `SocketWriter` is additionally not exported: the class line carries no
   `qor_pp_module_interface` (`socketwriter.h:16`) while `SocketReader` does
   (`socketreader.h:15`) - anything but the ghost could not link it out of
   the dll.
- Copy-paste fossil in the guard: `socketsink.h:26` closes with
   `//QOR_PP_H_COMPONENTS_PIPELINE_SINKS_STDOFSTREAM` - the stdofstreamsink
   folder's macro name, copied along with the rest of the file.
- The pumps gate on the connector: `ReadBytes`/`WriteBytes` test
   `m_Connector && m_Connector->IsConnected()` and otherwise raise the flyer
   `continuable("Attempting to read from disconnected socket.")`
   (`socketsource.cpp:21-28`) / write to a disconnected socket
   (`socketsink.cpp:21-28`); the source maps a -1 receive to 0
   (`socketsource.cpp:29-32`); both pumps then split TLS failures from ordinary
   socket errors - `IsTlsErrorCode(result)` reports `serious` and returns 0, a plain
   negative a `continuable` (`socketsource.cpp:36-45`, `socketsink.cpp:32-41`,
   comment `socketsource.cpp:33-35`) - because a `SecureSocket` reports failures in
   their own positive code space; `ReadBytesAsync` awaits `AsyncReceive` and applies
   the same split (`socketsource.cpp:49-68`).
- Link line vs graph: eight libraries (`CMakeLists.txt:14-15`: `qor_module
   qor_thread qor_signals qor_pipeline qor_platform qor_sockets
   qor_asyncioservice qor_error`) against two in `deps.dot:127` and
   `repo_map.md:106` (`qor_module`, `qor_thread`); grep across the folder
   finds no use of `qor_signals` or `qor::thread` at all - the only
   near-miss is the `currentthread.h` include at `socketconnector.h:7`,
   which belongs to `qor_current`, also absent from the link line.
- Folder: 15 files, 1,088 physical lines - seven declared TUs (`CMakeLists.txt:
      3-4`: bootstrap 15, `socketconnector.cpp` 363, `securesocketconnector.cpp` 121,
      `socketsink.cpp` 45, `socketwriter.cpp` 73, `socketreader.cpp` 53,
      `socketsource.cpp` 70 = 740 lines), six headers (90+90+39+26+31+49 = 325),
      `purpose.md` 8, `CMakeLists.txt` 15.
- Judge evidence: the judge command is `cmake --build cmakebuild --target
     qor_socketconnector --parallel 8`; it names no artifact file, so the
     instrument cannot date it from a build output. The folder read above is the
     current tree read for this stamp.

## Failure modes

- A dual-stack host whose first `getaddrinfo` result is unreachable fails
  the connect even though a working address was returned: the loop returns
  after one attempt (`socketconnector.cpp:132`), and nothing in the result
  vector is tried - the failure looks like "host down" when it is
  "first A/AAAA record down".
- Latent socket misbehaviour from silently-dropped options: `Configure(host,
  port, ip, fam, flags, true /*nodelay*/, ..., 5 /*timeout*/)` compiles,
   stores, connects - and applies none of the three (`socketconnector.cpp:
   145-147` vs the commented parameters at `:150`); latency and hang
   symptoms will be blamed on the network, not the connector.
- The deprecated `SocketWriter<T>` path corrupts payloads without complaining:
   host-order bytes are written despite the network-order intent
   (`socketwriter.cpp:54-71`), and for unit sizes > 1 byte the `memcpy`
   length bug (`socketwriter.h:55`) truncates each chunk to one byte per
   unit - the ghost `qor_socketclient` is the only consumer, and it is the
   only thing that would ever notice.

## See also

[[qor_pipeline]] [[qor_sockets]] [[qor_asyncioservice]] [[qor_netclient]]
[[qor_netserver]] [[qor_socketclient]] [[qor_fileconnector]]
[[qor_pipeconnector]] [[qor_error]] [[qor_module]] [[qor_platform]]
[[qor_stdfstreamconnector]] [[qor_stdofstreamsink]] [[qor_obex]]