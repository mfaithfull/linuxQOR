# Bluetooth AF_BTH (RFCOMM) Socket Support Design

Adds end-to-end Bluetooth RFCOMM socket support to the Windows socket layer so a Bluetooth server
component (and the OBEX protocol module's transport) can `socket → bind → listen → accept → send/recv`
over `AF_BTH`. This is "Piece 3" of the OBEX server plan. The design is Windows-first; the Linux twin
is noted as a follow-up.

## Objective

- Map the portable `AF_Bth` / `BTHProto_RFCOMM` vocabulary onto Winsock `AF_BTH` / `BTHPROTO_RFCOMM`.
- Serialize/deserialize `qor::Address` ↔ `SOCKADDR_BTH` for bind, connect, accept and peer/local decode.
- Fix the accept path so an `AF_BTH` listener can accept (same-provider accept socket, address decode,
  auto-assigned channel retrieval).
- Keep the existing overlapped/IOCP async model, with an empirical validation and a documented fallback.
- Resolve the SDP advertise-vs-bind policy (bind ignores `serviceClassId`).

## Current state (what exists)

- **Vocabulary:** `socketdefs.h` defines `AF_Bth = 32` and `BTHProto_RFCOMM = 3`; `address.h` has an
  unused `sa.BluetoothAddress` member (`btAddr`, `serviceClassId`, `port`). `ObExProtocol` already
  declares `AF_Bth`/`Sock_Stream`/`BTHProto_RFCOMM` (informational until this layer exists).
- **Socket stack:** `ISocket` (`src/framework/io/network/isocket.h`) passes `Address` by reference;
  `Sockets::CreateSocket(AF,Type,Protocol,ioSession)` (`sockets.h:29`) constructs a platform socket and
  enrolls it in the IOCP session. Windows impl `win::Sockets` (`src/platform/os/windows/io/network/sockets.cpp:70-80`)
  does `WSAStartup(MAKEWORD(2,2))` (sufficient for AF_BTH) and `new_ref<win::Socket>(AF,Type,Protocol)`.
- **Async model:** sockets are created overlapped (`WSA_FLAG_OVERLAPPED`, `win/socket.cpp:39`); the data
  path is async IOCP (`WSARecv`/`WSASend` via `IOCPInitiator`/`SocketRecvOperation`/`SocketSendOperation`);
  accept is async `AcceptEx` + `GetAcceptExSockaddrs` + `SO_UPDATE_ACCEPT_CONTEXT`
  (`socketacceptimpl.cpp`); **bind/listen are synchronous only** (`IOCPInitiator::Bind/Listen` return -1,
  "Windows doesn't provide async bind").
- **Advertising:** `DeviceService::RegisterLocalService` (public) advertises a service class via SDP
  (`BluetoothSetLocalServiceInfo`); the well-known-name table knows `0x1105`/`0x1106`.
- **api_layer:** `winsock2/ws2.h/.cpp` runtime-binds `socket/bind/listen/accept/connect/send/recv/
  WSAIoctl/WSASetService/...` via `qor_pp_useswinapi` + `Library::Call`. These are family-agnostic
  pass-throughs, so an `AF_BTH` socket flows through them unchanged. `AF_BTH`/`SOCKADDR_BTH`/
  `BTHPROTO_RFCOMM` are compile-time SDK constants in `ws2bth.h` — **not** DLL exports, so no wrapper is
  needed, but `ws2bth.h` is **not** pulled in by `winsock2.h`/`mswsock.h` and must be included explicitly.
  SDK 10.0.26100 `ws2bth.h` has all constants (`AF_BTH 32`:47, `SOCKADDR_BTH`:56-62, `BTHPROTO_RFCOMM 3`:72,
  `BT_PORT_ANY`:38) gated on `NTDDI >= XPSP2`; the project pins `_WIN32_WINNT 0x0A00`, which satisfies it.

## Resolving the unknowns (from the research)

| # | Unknown / ambiguity | Resolution |
|---|--------------------|------------|
| U1 | Family/protocol mapping missing | Add `AF_Bth ↔ AF_BTH` (32↔32) to `AddressFamilyToWindows/FromWindows`; map protocol 3 → `BTHPROTO_RFCOMM` **when AF is Bluetooth** (resolves the `IPProto_GGP=3`/`BTHProto_RFCOMM=3` enum aliasing by family context, since a bare switch cannot distinguish equal values). |
| U2 | No `SOCKADDR_BTH` serialization | Add a family-dispatching `Address ↔ sockaddr` serializer in `win/socket.cpp`; include `<ws2bth.h>`; add Bluetooth accessors to `Address`. |
| U3 | Accept socket hard-coded `AF_INet` | `AcceptEx` requires the accept socket to come from the **same provider** as the listener. Store the listener's AF/Type/Protocol and create the client socket with them (not `AF_INet`). |
| U4 | Accept address never decoded | Decode `GetAcceptExSockaddrs` local/remote `SOCKADDR_BTH` into `qor::Address` (fills the `//TODO` at `socketacceptimpl.cpp:95-96`); grow the accept address buffer past 44 bytes/side (`SOCKADDR_BTH` is 30 bytes → needs ≥46/side). |
| U5 | Auto-assigned channel retrieval | `GetSockName` is broken (uninitialized `socklen_t`, address discarded). Fix it; it is required to read the channel after a `BT_PORT_ANY` bind (MSDN-recommended). |
| U6 | `serviceClassId` on bind | **MSDN: bind ignores `serviceClassId`** and does not advertise. SDP port resolution via `serviceClassId` is a **connect** feature. Corrects `docs/obex_protocol_design.md:322-323`. Server binds a channel (or `BT_PORT_ANY`) and advertises separately via `DeviceService::RegisterLocalService`. |
| U7 | Port byte order | Undocumented on MSDN. `BT_PORT_ANY = (ULONG)-1` is host-shaped; default to **host order** for `sa.BluetoothAddress.port` (no `htons`, unlike IPv4 `sin_port`) and confirm empirically in the spike. |
| U8 | Overlapped/IOCP support by the RFCOMM NSP | **Unverified.** Empirically test overlapped `WSARecv`/`WSASend`/`AcceptEx` + `CreateIoCompletionPort` + `WSAPoll` + `SO_RCVTIMEO` on an `AF_BTH` socket. If unsupported, fall back to a blocking-socket + thread model (see §6). |
| U9 | Client resolve path | `getaddrinfo` does not support `AF_BTH`. Build `SOCKADDR_BTH` directly (remote `btAddr` + `serviceClassId`/`port`); `serviceClassId` gives SDP resolution on connect. |
| U10 | TLS | Opt-in via `TlsConfig` only; an RFCOMM server omits it (`netserver.cpp:120`). No `SecureSocket` changes. |

## Chosen design

### 1. Mapping layer (`src/platform/os/windows/io/network/socket.cpp`)

- `AddressFamilyToWindows`: add `case AF_Bth: domain = AF_BTH;`. `AddressFamilyFromWindows`: add the
  reverse (`AF_BTH → AF_Bth`). Values already match (32).
- Protocol: the `win::Socket` constructor already has the `AF`, so resolve the 3-aliasing there:
  ```cpp
  int protocol = (AF == AF_Bth && Protocol == BTHProto_RFCOMM)
               ? BTHPROTO_RFCOMM            // 3, the RFCOMM protocol id
               : ProtocolToWindows(Protocol);
  ```
  (`BTHPROTO_RFCOMM == 3`; `ProtocolToWindows` keeps its existing IP-only switch.) Add `WSASocket`
  failure checking (currently unchecked).

### 2. Address serialization (`win/socket.cpp` + `addresshelpers.h` + `address.h/.cpp`)

- Include `<ws2bth.h>` after `winsock2.h` in the Bluetooth-touching TUs.
- Family-dispatching converters:
  - `Address → sockaddr`: if `sa_family == AF_Bth`, build `SOCKADDR_BTH{ AF_BTH, btAddr, serviceClassId,
    port }` (30 bytes packed, fits the 30-byte `sa_data` union); else existing `sockaddr_in`/`sockaddr_in6`.
  - `SOCKADDR_BTH → Address`: copy `btAddr`, `serviceClassId`, `port`, set `sa_family = AF_Bth`.
- Bind/Connect use the dispatcher with the correct addrlen (`sizeof(SOCKADDR_BTH)` = 30, not 16).
- `Address` helpers: add `SetBluetoothAddress(uint64_t, const GUID&, unsigned long port)` and
  `GetBluetoothAddress()`; make `GetPort()`/`GetIPV4Address()` family-aware (or add a Bluetooth port
  accessor) so they stop reinterpreting the union as `IPAddress`. `netserver.cpp:112` logging must not call
  `GetIPV4Address()` on a Bluetooth address.
- Port stored **host order** in `sa.BluetoothAddress.port` (U7), pending empirical confirmation.

### 3. Accept path

- **Same-provider accept socket:** store the listener's `AF/Type/Protocol` (on `win::Socket` or the
  framework `Socket`) and, in the framework accept path (`src/framework/io/network/socket.cpp:34-44`),
  create the client socket with the **listener's** family/protocol instead of the hard-coded `AF_INet`.
  The `ISocket::Accept` signatures carry no family parameter, so the listening socket must expose it
  (a getter or stored fields) or `NetworkServer` constructs the client socket. Recommend exposing the
  family/protocol on the socket and using it in `Accept`.
- **AcceptEx buffer:** grow the per-side address buffer past 44 bytes (currently 88 total / 44 per side,
  `acceptop.h:39`, assert `socketacceptimpl.cpp:19-22`); `SOCKADDR_BTH` needs ≥46/side. Use e.g. 64/side
  and update the static assert.
- **Decode:** fill the `//TODO` — decode local + remote `SOCKADDR_BTH` from `GetAcceptExSockaddrs` into
  `qor::Address` (remote `btAddr`/`port`, local assigned channel).
- **GetSockName/GetPeerName:** initialize `socklen_t` to the correct size and decode the address; this is
  how the server reads its auto-assigned RFCOMM channel.

### 4. Bind / channel strategy (server)

- Bind with `btAddr = 0` (stack picks the local radio address), `port = BT_PORT_ANY` (auto channel),
  `serviceClassId` left zero (ignored on bind). Then `GetSockName` to learn the assigned channel (1–30).
- Only 30 RFCOMM server channels exist per device; the channel is reserved until `closesocket`.
- Advertise the service class **separately** via `DeviceService::RegisterLocalService` (SDP), not via bind.
  Clients resolve the channel on connect via `serviceClassId` (SDP) or use the known channel. The SDP
  record must carry the bound channel — confirm empirically (U8 spike covers SDP association).

### 5. Client connect path

- `SocketConnector::ConnectToAddress` cannot use `getaddrinfo` for `AF_Bth`. Build `SOCKADDR_BTH` directly:
  remote `btAddr` + `serviceClassId` (SDP resolution on connect) or an explicit `port`. The async connect
  operation (`socketconnectimpl.cpp:48`, IP-only `ip_endpoint_to_sockaddr`) needs a Bluetooth branch too.

### 6. Async model — keep IOCP, with a fallback

- **Primary:** keep the existing overlapped/IOCP model (bind/listen sync, data + accept async). This
  requires the RFCOMM NSP to support overlapped I/O and `AcceptEx` (U8). Validate empirically.
- **Fallback (if U8 fails):** a blocking-socket + thread-per-connection model for the Bluetooth server,
  mirroring `PipeServer`'s extra machinery (active-session counter drained before the workflow completes).
  Bind/listen are already synchronous, so only the data/accept path changes. This is a significant fork;
  the spike decides.

### 7. TLS

Unchanged. `SecureSocket` is only constructed when a `TlsConfig` is supplied; an RFCOMM server omits it.

### 8. Linux (follow-up, out of scope here)

Linux uses `AF_BLUETOOTH = 31` (≠ 32), `BTPROTO_RFCOMM = 3`, `sockaddr_rc`, and an io_uring async layer.
The qor enum value 32 matches Windows only; a cross-platform design needs per-OS constant mapping. Noted
as a follow-up; this design is Windows-first.

## File changes summary

| File | Change |
|---|---|
| `src/platform/os/windows/io/network/socket.cpp` | `AF_Bth↔AF_BTH` family mapping; protocol-3→RFCOMM by family; `WSASocket` failure check; family-dispatching `Address↔SOCKADDR_BTH` in Bind/Connect/ReceiveFrom/SendTo; accept/peer/local decode; fix GetSockName/GetPeerName lengths; store listener family/protocol. |
| `src/platform/os/windows/io/network/socket.h` | Expose listener AF/Type/Protocol; declare Bluetooth serializer helpers. |
| `src/platform/os/windows/io/network/addresshelpers.h` | Add `SOCKADDR_BTH` ↔ `Address` converters (include `<ws2bth.h>`). |
| `src/framework/io/network/address.h/.cpp` | Bluetooth accessors (`Set/GetBluetoothAddress`); family-aware `GetPort`/`GetIPV4Address`. |
| `src/framework/io/network/socket.cpp` | Accept path uses the listener's family/protocol (drop hard-coded `AF_INet`). |
| `src/components/io/pipeline/operations/socketacceptimpl.*` + `acceptop.h` | Grow accept address buffer past 44/side; decode `GetAcceptExSockaddrs` into `qor::Address` (fill `//TODO`). |
| `src/components/io/pipeline/connectors/socketconnector/socketconnector.cpp` | Bluetooth branch in connect (direct `SOCKADDR_BTH`, no `getaddrinfo`). |
| `src/platform/os/windows/io/network/CMakeLists.txt` | No new lib; ensure `<ws2bth.h>` is reachable (SDK header). |

No api_layer change needed — `socket/bind/listen/accept/connect/send/recv/WSAIoctl/WSASetService` are
already wrapped and family-agnostic; `AF_BTH`/`SOCKADDR_BTH`/`BTHPROTO_RFCOMM` are SDK constants.

## Verification

1. **Empirical spike first (decides U7/U8):** a small Winsock program that
   `socket(AF_BTH, SOCK_STREAM, BTHPROTO_RFCOMM)` → `bind(BT_PORT_ANY)` → `getsockname` (channel) →
   `listen` → pair a phone → `accept` → `WSARecv`/`WSASend` overlapped + IOCP enroll → `WSAPoll` →
   `SO_RCVTIMEO`. Confirm: channel retrieval, port byte order, overlapped/AcceptEx support, WSAPoll,
   timeouts. If overlapped fails, switch to the blocking fallback (§6).
2. Build `winqor_sockets`, `qor_host`, and a Bluetooth-server test target (one target per command).
3. Unit/integration: family mapping round-trip; `Address↔SOCKADDR_BTH` serialization (30-byte packed);
   accept decodes remote `btAddr` and local channel; bind with a fixed channel and with `BT_PORT_ANY`.
4. End-to-end: register the OBEX service (`0x1105`) via `DeviceService`, bind RFCOMM, connect from a
   phone, run an OBEX PUT/GET over the socket.
5. Confirm no regression on the IPv4 path (family dispatcher defaults to the existing `sockaddr_in`).

## Decisions (resolved)

1. **Mapping by family context** for the protocol-3 aliasing (U1), resolved in the `win::Socket` ctor.
2. **Port byte order:** host order for `sa.BluetoothAddress.port` (U7), confirmed in the spike.
3. **Accept socket family:** taken from the listener (U3), exposed on the socket.
4. **Channel strategy:** `BT_PORT_ANY` + `GetSockName` (MSDN-recommended), advertise via `DeviceService`
   (U6); corrects the OBEX design's bind-`serviceClassId` assumption.
5. **Async model:** keep IOCP primary; blocking+thread fallback only if the spike shows the RFCOMM NSP
   lacks overlapped/`AcceptEx` support (U8).
6. **Client path:** direct `SOCKADDR_BTH` with `serviceClassId` SDP resolution (U9).
7. **TLS:** unchanged, opt-in (U10).
8. **Linux:** follow-up; Windows-first (per-OS constant mapping later).

## References

- SDK `um/ws2bth.h` — `AF_BTH`:47, `SOCKADDR_BTH`:56-62 (packed 30 bytes, no scopeId), `BTHPROTO_RFCOMM`:72,
  `BT_PORT_ANY`:38, `BTH_SET_SERVICE`:111-139, `SO_BTH_*`:82-86.
- SDK `shared/bthdef.h:450` — `BTH_ADDR` = `ULONGLONG`.
- `src/framework/io/network/isocket.h`, `socket.h/.cpp`, `sockets.h/.cpp`, `address.h/.cpp`, `socketdefs.h`.
- `src/platform/os/windows/io/network/socket.h/.cpp`, `sockets.cpp`, `addresshelpers.h`.
- `src/components/io/pipeline/operations/socketacceptimpl.cpp`, `acceptop.h`; `socketconnector.cpp`.
- `src/components/io/network/server/netserver.cpp` (bind/listen/accept/session shape).
- `docs/obex_protocol_design.md` (§7 transport integration; the bind-`serviceClassId` assumption corrected here).
- `docs/bthLocalServiceDiscovery.md`, `src/framework/io/bluetooth/deviceservice.h` (advertising path).