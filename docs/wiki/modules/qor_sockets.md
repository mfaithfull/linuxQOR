---
Type: WikiPage
PageType: module
Title: "qor_sockets"
Target: qor_sockets
Status: current
LastVerified: 2026-11-29
Claims: 12
Summary: "Socket subsystem over registered OS twins; five of eleven .cpp built, CreateSocket answers null, SetRecvTimeout is a portable stub, the linker-pull hook it declares is defined only by those twins, and the portable half now carries an OpenSSL SecureSocket decorator."
Anchors:
  - { kind: in-tree, path: src/framework/io/network, symbol: qor_sockets, verified: 2026-11-17 }
  - { kind: in-tree, path: src/framework/io/network/CMakeLists.txt, symbol: qor_sockets, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/CMakeLists.txt, anchor: commit:e337763298f67b6be92c3694bd9349e4068cbb4d, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/sockets.cpp, symbol: Sockets, verified: 2026-11-17 }
  - { kind: in-tree, path: src/framework/io/network/sockets.h, symbol: ImplementsSockets, verified: 2026-11-17 }
  - { kind: in-tree, path: src/framework/io/network/socket.h, symbol: Socket, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/socket.h, symbol: SetRecvTimeout, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/CMakeLists.txt, anchor: commit:65e93f974915d54547becd3c9eb539a71f9a9b64, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/securesocket.h, symbol: SecureSocket, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/securesocket.cpp, symbol: SecureSocket, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/io/network/tlsconfig.h, symbol: TlsConfig, verified: 2026-11-28 }
  - { kind: in-tree, path: src/platform/os/windows/io/network/winqor_sockets.cpp, symbol: regSockets, verified: 2026-11-17 }
  - { kind: in-tree, path: src/framework/io/network/CMakeLists.txt, anchor: commit:35e2dfe157ca7cd53ca42789b334254d4b5bdaeb, verified: 2026-11-29 }
Sources:
  - hook-65e93f9749-qor_sockets
  - hook-e337763298-qor_sockets
  - hook-35e2dfe157-qor_sockets
Judges:
  - cmake --build cmakebuild --target qor_sockets --parallel 8
---

# qor_sockets

"Network sockets + addressing via platform layer modules." (`docs/agent/purposes.md:49`); the folder's
`purpose.md` is that sentence in full. Built SHARED from five translation units -
`qor_sockets.cpp sockets.cpp socket.cpp address.cpp securesocket.cpp` - at version 0.5.0
(`src/framework/io/network/CMakeLists.txt:4`).

- 21 of the 281 `CMakeLists.txt` under `src`, `test` and `examples` name it. Its `docs/agent/repo_map.md`
  row (L62) is the only dependency row in that index written as prose - `-> (portable/os libs only)` -
   instead of target names; the names are `qor_module qor_host qor_current qor_sync qor_platform
   qor_issue qor_interception qor_asyncioservice qor_task` plus `QorOpenSSL` on every platform and
  `ws2_32 winqor_sharedbootstrap` in the Windows branch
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
- `QOR_SOCKETS` has 78 hits in 15 files in `src`: 69 in 8 files in this folder (`socket.h` alone holds
  34), one at `src/framework/io/async/interface.h:12`, and 4 in each OS twin. `Sockets` and
  `ImplementsSockets` carry the compiler-independent
  `qor_pp_module_interface` (`sockets.h:14,19`), but `Socket` carries the GCC-only
  `qor_pp_module_interface_gcc` at class level (`socket.h:22`; forward declarations at `isocket.h:20`
  and `src/framework/io/async/interface.h:12`) - defined empty under MSVC
  (`src/configuration/configuration.h:43`) - so under the judge's own compiler its export direction
  rests entirely on the 34 per-member markers.
- `Socket` now declares a receive-timeout seam: `SetRecvTimeout(time_t, time_t)`
   (`socket.h:59-61`) is virtual and the portable base returns false
   (`socket.cpp:203-207`), leaving the timed read to the OS twin that can make a
   timeout look like a closed socket.
- The portable half carries TLS: `SecureSocket` is a portable OpenSSL decorator over `Socket`, one
  implementation for both platforms (`securesocket.h:27-33`); TLS failures come back in their own
  positive code space, `TLS_ERROR_BASE | SSL_get_error` (`securesocket.h:16-25`), the OpenSSL types
  stay behind a pimpl (`securesocket.h:74-77`), and the BIO mode is fixed by first use - sync and
  async I/O must not mix on one connection (`securesocket.h:79-83`). `TlsConfig` is plain data, PEM
  inline or by path (`tlsconfig.h:34-56`); the bootstrap registers the class for `new_ref` with
   params (`qor_sockets.cpp:21-23`), and the async `Accept` overload went virtual so the decorator can
   override it (`socket.h:37`).
- Accept is cancellable since `commit:35e2dfe157`: `AcceptAsync` takes a
   `CancellationToken&&` (`isocket.h:35`, `socket.h:38`), the portable async `Accept`
   overload `sync_wait`s `AcceptAsync` with the caller's token (`socket.cpp:34-43`),
   and `SecureSocket` overrides the async `Accept` and forwards the token to the
   inner socket before wrapping (`securesocket.h:48`, `securesocket.cpp:721-738`);
   the link line gained `qor_task` in the same commit (`CMakeLists.txt:14-15`).
- QORTest is its only test consumer (`platform/test_network.cpp` in `test/CMakeLists.txt:69`), and a
  provider twin is always linked with it - `linqor_sockets` (L95) on Linux, `winqor_sockets` (L107) on
  Windows. Line 200 stores `qor::ImplementsSockets()` in a global `bool requiresSockets` that is never
  read; the canonical form of that line is the macro `qor_pp_module_requires(_X)`
  (`src/configuration/configuration.h:35`), which this tree's only network test hand-rolls instead.

## Failure modes

- The linker-pull hook is declared for everyone and defined by none of this. "All libraries providing
  an implementation of Sockets also need to export this function so that the linker can find them"
  (`src/framework/io/network/sockets.h:13-14`) declares `qor::ImplementsSockets()`; no built file in
  this folder defines it. Only the twins do - `qor_pp_module_provide(WINQOR_SOCKETS,Sockets)`
  (`src/platform/os/windows/io/network/sockets.cpp:38`) expands to the definition
  (`src/configuration/configuration.h:37`) - so linking `qor_sockets` alone leaves the one tree call,
  `test/platform/test_network.cpp:200`, unresolved, and QORTest is green only because both its per-OS
  lines force a twin in.
- The addressing family is on disk but compiled into nothing. `CMakeLists.txt:5` is a commented-out
  source list naming the six `.cpp` of the `ipaddress/ipv4address/ipv6address/ipendpoint/ipv4endpoint/
  ipv6endpoint` pairs; all twelve files exist, the largest is `ipv6address.cpp` at 8026 B, and none of
  the six appears in any other source list in the tree. The surviving headers are not inert:
  `ipendpoint.h` is included by four Windows files (`src/platform/os/windows/io/network/addresshelpers.h:36`,
  `io/async/operations/connectop.h:13`, `recvfromop.h:14`, `sendtoop.h:13`), and `IPEndpoint` is inline
  except `to_string()` and `from_string()` (`ipendpoint.h:36,38`), which are defined only in the
  unbuilt `ipendpoint.cpp:10-30`. Nothing calls those two members today, so every current consumer
  links; the first one who does meets an unresolved external from a header that was included.
- The original socket cases still assert nothing. `canCreateSocket`
  (`test/platform/test_network.cpp:215-224`) calls `CreateSocket` and shuts the subsystem down without a
  single assertion - null socket or real one, the suite passes. The skip signal computed at L200 is
  never read, so there is no path on which these tests abstain, and the commented-out
  `canConnectSocket` block (L227-244) still holds a `new_ref<Sockets>()` (L230). That test file also
  `#include <winsock2.h>` directly with `#undef SetPort/min/max` (L30-35) - the abstraction it tests
  leaks through its own includes. The assertions the suite lacked now sit in the two TLS cases:
  `canPerformTlsHandshake` (L249-371) drives a real loopback handshake with an echo and an `http/1.1`
  ALPN check, and `canPerformTlsHandshakeOverMemorySockets` (L376-454) drives the memory-BIO path over
  an in-memory socket pair (`MemorySocket`, L66-197) with no network and no io context.
- The dependency index orders this target before its own dependency. `docs/agent/repo_map.md` puts
  `qor_sockets` at layer 7 (L138: `7. qor_platform qor_arch qor_compiler qor_filesystem qor_sockets`)
  and `qor_asyncioservice` - named in this target's link line
  (`src/framework/io/network/CMakeLists.txt:15`) - at layer 8 (L139). CMake does not read the prose, so
  nothing fails; the numbered order, which `qor_pipeline`'s page and others cite as the build order,
  is wrong here in both directions at once.

## See also

[[qor_asyncioservice]] [[qor_dynamiclibrary]] [[qor_pipeline]] [[qor_module]]

