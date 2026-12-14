---
Type: WikiPage
PageType: module
Title: "qor_sockets"
Target: qor_sockets
Status: current
LastVerified: 2026-12-14
Claims: 12
Summary: "Socket subsystem over registered OS twins; five of eleven .cpp built, CreateSocket answers null, SetRecvTimeout is a portable stub, the linker-pull hook it declares is defined only by those twins, and the portable half now carries an OpenSSL SecureSocket decorator plus Bluetooth addressing and family accessors."
Anchors:
  - { kind: in-tree, path: src/framework/io/network, symbol: qor_sockets, verified: 2026-11-17 }
  - { kind: in-tree, path: src/framework/io/network/CMakeLists.txt, symbol: qor_sockets, verified: 2026-12-14 }
  - { kind: in-tree, path: src/framework/io/network/CMakeLists.txt, anchor: commit:e337763298f67b6be92c3694bd9349e4068cbb4d, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/sockets.cpp, symbol: Sockets, verified: 2026-11-17 }
  - { kind: in-tree, path: src/framework/io/network/sockets.h, symbol: ImplementsSockets, verified: 2026-11-17 }
  - { kind: in-tree, path: src/framework/io/network/socket.h, symbol: Socket, verified: 2026-12-14 }
  - { kind: in-tree, path: src/framework/io/network/socket.h, symbol: SetRecvTimeout, verified: 2026-12-14 }
  - { kind: in-tree, path: src/framework/io/network/CMakeLists.txt, anchor: commit:65e93f974915d54547becd3c9eb539a71f9a9b64, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/securesocket.h, symbol: SecureSocket, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/securesocket.cpp, symbol: SecureSocket, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/tlsconfig.h, symbol: TlsConfig, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/address.h, symbol: Address, verified: 2026-12-14 }
  - { kind: in-tree, path: src/platform/os/windows/io/network/winqor_sockets.cpp, symbol: regSockets, verified: 2026-11-17 }
  - { kind: in-tree, path: src/framework/io/network/CMakeLists.txt, anchor: commit:35e2dfe157ca7cd53ca42789b334254d4b5bdaeb, verified: 2026-11-29 }
  - { kind: in-tree, path: src/framework/io/network/CMakeLists.txt, anchor: commit:ef852453fdb6f375d32c9e43fa4cfcd6109e23dc, verified: 2026-12-14 }
Sources:
  - hook-65e93f9749-qor_sockets
  - hook-e337763298-qor_sockets
  - hook-35e2dfe157-qor_sockets
  - hook-ef852453fd-qor_sockets
Judges:
  - cmake --build cmakebuild --target qor_sockets --parallel 8
---

# qor_sockets

"Network sockets + addressing via platform layer modules." (`docs/agent/purposes.md:49`); the folder's
`purpose.md` is that sentence in full. Built SHARED from five translation units -
`qor_sockets.cpp sockets.cpp socket.cpp address.cpp securesocket.cpp` - at version 0.5.0
(`src/framework/io/network/CMakeLists.txt:4`).

- 25 of the 313 `CMakeLists.txt` under `src`, `test` and `examples` name it standalone (excluding the
  `winqor_sockets`/`linqor_sockets` twins). Its `docs/agent/repo_map.md` row (L60) is the only dependency
  row in that index written as prose - `-> (portable/os libs only)` - instead of target names; the names
  are `qor_module qor_host qor_current qor_sync qor_platform qor_issue qor_interception qor_asyncioservice
  qor_task` plus `QorOpenSSL` on every platform and `ws2_32 winqor_sharedbootstrap` in the Windows branch
  (`src/framework/io/network/CMakeLists.txt:14-25`).
- It is one leg of the same three-way split as [[qor_dynamiclibrary]]: `winqor_sockets`
  (`src/platform/os/windows/io/network/CMakeLists.txt:2`) and `linqor_sockets`
  (`src/platform/os/linux/io/network/CMakeLists.txt:1`) link *back against it*
  (`target_link_libraries(${target} qor_sockets ... winqor_api_winsock2 winqor_sharedbootstrap)`,
  Windows CMakeLists:14-15)
  and register the real classes inside their `ThisModule()`:
  `static qor::TypeRegEntry< qor::io::network::win::Sockets, qor::io::network::Sockets > regSockets;`
  plus a `TypeRegEntryWithParams` for `Socket` (`src/platform/os/windows/io/network/winqor_sockets.cpp:45-46`).
  That registration, not a link edge, is what `new_ref<Sockets>()` resolves to.
- The portable half is a documented refuser. `Sockets::CreateSocket` builds an empty ref and returns it,
  `GetAddressInfo` returns -1, `Setup`/`Shutdown` are empty
  (`src/framework/io/network/sockets.cpp:17-30`), and the header says so in advance - "Empty base
   implementation of Sockets subsystem" (`src/framework/io/network/sockets.h:18`). None of the five
   built files names a winsock symbol - the TLS leg is OpenSSL (`securesocket.cpp`); the seam is
   `ExternalFactory`, `SocketsGUID`
   (`sockets.h:40-42`) and the two `TypeRegEntry` lines above.
- `QOR_SOCKETS` has 94 hits in 23 files in `src`: 72 in 9 files in this folder (`socket.h` alone holds
  32), one at `src/framework/io/async/interface.h:14`, and the rest in the OS twins. `Sockets` and
  `ImplementsSockets` carry the compiler-independent
  `qor_pp_module_interface` (`sockets.h:14,19`), but `Socket` carries the GCC-only
  `qor_pp_module_interface_gcc` at class level (`socket.h`; forward declarations at `isocket.h:21`
  and `src/framework/io/async/interface.h:14`) - defined empty under MSVC
  (`src/configuration/configuration.h:43`) - so under the judge's own compiler its export direction
  rests entirely on the per-member markers.
- `Socket` declares a receive-timeout seam and, since `commit:ef852453fd`, family accessors:
  `SetRecvTimeout(time_t, time_t)` (`socket.h:61`, comment `:59-60`) is virtual and the portable base
  returns false (`socket.cpp:209-213`), leaving the timed read to the OS twin; and `GetAddressFamily()`,
  `GetType()` and `GetProtocol()` (`socket.h:66-68`) expose the `m_addressFamily`/`m_type`/`m_protocol`
  the constructors store (`socket.cpp:13-27`, defaults `AF_Unspecified`/`Sock_Stream`/`IPProto_IP` at
  `:16-18`), protected members at `:72-74`.
- The portable half carries TLS: `SecureSocket` is a portable OpenSSL decorator over `Socket`, one
  implementation for both platforms (`securesocket.h:27-33`); TLS failures come back in their own
  positive code space, `TLS_ERROR_BASE | SSL_get_error` (`securesocket.h:16-25`), the OpenSSL types
  stay behind a pimpl (`securesocket.h:74-77`), and the BIO mode is fixed by first use - sync and
  async I/O must not mix on one connection (`securesocket.h:79-83`). `TlsConfig` is plain data, PEM
  inline or by path (`tlsconfig.h:34-56`); the bootstrap registers the class for `new_ref` with
   params (`qor_sockets.cpp:21-23`), and the async `Accept` overload went virtual so the decorator can
   override it (`socket.h:37`).
- Accept is cancellable since `commit:35e2dfe157`, and family-aware since `commit:ef852453fd`:
   `AcceptAsync` takes a `CancellationToken&&` (`isocket.h:35`, `socket.h:38`), the portable async
   `Accept` overload `sync_wait`s `AcceptAsync` with the caller's token and builds the client socket from
   the listener's `GetAddressFamily()`/`GetType()`/`GetProtocol()` (`socket.cpp:40-50`, the client at
   `:42-45`, the `sync_wait` at `:47`) - so an `AF_Bth` listener accepts `AF_Bth` clients - and
   `SecureSocket` overrides the async `Accept` and forwards the token to the inner socket before
   wrapping (`securesocket.h:48`, `securesocket.cpp:721-738`); the link line gained `qor_task` in the
   `35e2dfe157` commit (`CMakeLists.txt:14-15`).
- Bluetooth addressing is now first-class: `Address` (`address.h:17`) carries `SetBluetoothAddress`
  (`:32`) and `GetBluetoothAddress` (`:33`) over a `sa.BluetoothAddress` struct (`:41-46` - `btAddr`,
  `serviceClassId`, `port` as RFCOMM channel or L2CAP PSM); `address.cpp` returns an empty string from
  `GetIPV4Address` unless the family is `AF_INet` (`:58-61`) and branches `SetPort`/`GetPort` on `AF_Bth`
  for a host-order port. The Windows helpers follow: `addresshelpers.h` includes `ipendpoint.h` at `:18`
  and converts through `sockaddr_to_ip_endpoint` (`:22`), `ip_endpoint_to_sockaddr` (`:51`),
  `address_to_sockaddr` (`:86-110`, `AF_Bth` to `SOCKADDR_BTH`) and `sockaddr_to_address` (`:112-132`).
- Three test consumers link it: `QORTest` (`platform/test_network.cpp` in `test/CMakeLists.txt:69`, with
  a provider twin forced in - `linqor_sockets` at L94 on Linux, `winqor_sockets` at L104-105 on Windows),
  `QORTestBthSocket` (`test/platform/os/windows/io/network/CMakeLists.txt:16` links `qor_module qor_error
  qor_sockets winqor_sockets`, WIN32, added at `test/CMakeLists.txt:153`, four cases:
  `familyMappingRoundTrip`, `bluetoothAddressSerialization`, `ipv4AddressSerializationRoundTrip`,
  `bluetoothPortAccessors`) and `QORTestBthEcho` (`test/framework/io/network/bth_echo/CMakeLists.txt:16`
  links `qor_module qor_current winqor_thread qor_sockets winqor_sockets`, added by `ceafa44b`,
  `test/CMakeLists.txt:154`).

## Failure modes

- The linker-pull hook is declared for everyone and defined by none of this. "All libraries providing
  an implementation of Sockets also need to export this function so that the linker can find them"
  (`src/framework/io/network/sockets.h:13-14`) declares `qor::ImplementsSockets()`; no built file in
  this folder defines it. Only the twins do - `qor_pp_module_provide(WINQOR_SOCKETS,Sockets)`
  (`src/platform/os/windows/io/network/sockets.cpp:38`) expands to the definition
  (`src/configuration/configuration.h:37`) - so linking `qor_sockets` alone leaves the tree call
  `test/platform/test_network.cpp:201` unresolved, and the suite is green only because each consumer's
  per-OS line forces a twin in.
- The addressing family is on disk but compiled into nothing. `CMakeLists.txt:5` is a commented-out
  source list naming the six `.cpp` of the `ipaddress/ipv4address/ipv6address/ipendpoint/ipv4endpoint/
  ipv6endpoint` pairs; all twelve files exist, and none of the six appears in any other source list in the
  tree. The surviving headers are not inert: `ipendpoint.h` is included by four Windows files
  (`src/platform/os/windows/io/network/addresshelpers.h:18`, `io/async/operations/connectop.h:13`,
  `recvfromop.h:14`, `sendtoop.h:13`), and `IPEndpoint` is inline
  except `to_string()` and `from_string()` (`ipendpoint.h:36,38`), which are defined only in the
  unbuilt `ipendpoint.cpp:10-30`. Nothing calls those two members today, so every current consumer
  links; the first one who does meets an unresolved external from a header that was included.
- The original socket cases still assert nothing. `canCreateSocket`
  (`test/platform/test_network.cpp:216-225`) calls `CreateSocket` and shuts the subsystem down without a
  single assertion - null socket or real one, the suite passes. The skip signal computed at `:201` is
  never read, so there is no path on which these tests abstain, and the commented-out `canConnectSocket`
  block (`:228-245`) still holds a `new_ref<Sockets>()` (`:231`). That test file also
  `#include <winsock2.h>` directly with `#undef SetPort/min/max` (`:30-35`) - the abstraction it tests
  leaks through its own includes. The assertions the suite lacked now sit in the two TLS cases:
  `canPerformTlsHandshake` (`:250`) drives a real loopback handshake with an echo and an `http/1.1`
  ALPN check, and `canPerformTlsHandshakeOverMemorySockets` (`:377`) drives the memory-BIO path over
  an in-memory socket pair (`MemorySocket` at `:74`, `CreatePair` at `:83`) with no network and no io
  context.
- The dependency index orders this target before its own dependency. `docs/agent/repo_map.md` puts
  `qor_sockets` at layer 7 (L136: `7. qor_platform qor_arch qor_compiler qor_filesystem qor_sockets`)
  and `qor_asyncioservice` - named in this target's link line
  (`src/framework/io/network/CMakeLists.txt:15`) - at layer 8 (L137). CMake does not read the prose, so
  nothing fails; the numbered order, which `qor_pipeline`'s page and others cite as the build order,
  is wrong here in both directions at once.

## See also

[[qor_asyncioservice]] [[qor_dynamiclibrary]] [[qor_pipeline]] [[qor_module]] [[qor_obex]]