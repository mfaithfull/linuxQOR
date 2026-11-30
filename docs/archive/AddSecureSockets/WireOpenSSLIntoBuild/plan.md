---
Type: Plan
Title: "Wire OpenSSL into the build"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Add the OpenSSL find block to the root CMakeLists
    Status: Atomic
    Content:
  - Title: Install OpenSSL x64 under 3rdparty
    Status: Atomic
    Content:
  - Title: Link the OpenSSL interface into qor_sockets
    Status: Atomic
    Content:
  - Title: Configure and build qor_sockets with OpenSSL
    Status: Atomic
    Content:
---

## Goal

`qor_sockets` links OpenSSL 3.x through a configure-time find, ANGLE-style, on both Windows and Linux.

## Context

- Parent goal: provide a `SecureSocket` class extending `qor::io::network::Socket` inside `qor_sockets` at `src/framework/io/network`, before connector/server work.
- Parent decisions inherited: S1 decorator in `qor_sockets`; S2 OpenSSL 3.x provisioned ANGLE-style (`3rdparty/openssl/openssl-x64/{include,lib,bin}` on Windows, system `libssl-dev` on Linux), example DLL copy already handled by `$<TARGET_RUNTIME_DLLS>`; S3 enrollment rule; S4 `TlsConfig` value object; S5 connector design-only.
- Sibling titles: Define the TlsConfig and SecureSocket contract; Implement the SecureSocket TLS transform; Prove the TLS handshake over loopback; Record the connector integration design.
- The ANGLE precedent to copy: root `CMakeLists.txt:25-51` — `find_path(ANGLE_INCLUDE_DIR NAMES GLES3/gl3.h ... PATHS ${CMAKE_SOURCE_DIR}/3rdparty/angle/angle-x64/include "C:/Program Files/angle/include")`, `find_library` per lib, `FATAL_ERROR` with a `-DANGLE_ROOT`-style hint, then `add_library(OpenGLES3 INTERFACE)` + `target_include_directories`/`target_link_libraries`.
- `qor_sockets` CMakeLists (`src/framework/io/network/CMakeLists.txt:25`) links `${portable_libraries} ${os_libraries}`; Windows `os_libraries` is `ws2_32`.
- No `find_package(OpenSSL)` exists anywhere in the tree; `3rdparty/` currently holds `angle` and `glad`.

## Decisions

- W1: The find block lives in the root `CMakeLists.txt` beside the ANGLE block and publishes one `INTERFACE` target (`QorOpenSSL`) so any subdirectory links it by name, exactly as `OpenGLES3` is consumed.
- W2: On Windows prefer CMake's built-in `find_package(OpenSSL)` with `OPENSSL_ROOT_DIR` pointed at `3rdparty/openssl/openssl-x64` when the folder exists, falling back to explicit `find_path`/`find_library` against the same paths plus Program Files — the ANGLE shape, using the imported `OpenSSL::SSL`/`OpenSSL::Crypto` targets when found.
- W3: DLL vs static decides runtime shipping. A DLL package is preferred and the `QorOpenSSL` interface must carry imported targets (`OpenSSL::SSL`/`OpenSSL::Crypto`) so the existing `$<TARGET_RUNTIME_DLLS>` POST_BUILD copies (`test/CMakeLists.txt:109-116`, `examples/advanced/httpserver/CMakeLists.txt:29-35`) place `libssl-3-x64.dll`/`libcrypto-3-x64.dll` beside the executables that link SSL; a final executable that uses SSL and lacks such a copy gets one added. A static-only package instead links the static libs into `qor_sockets` (the SHARED lib embeds OpenSSL — no DLLs to ship, no copy commands, but every consumer of `qor_sockets` carries OpenSSL code).

## Add the OpenSSL find block to the root CMakeLists

Edit `CMakeLists.txt`: after the ANGLE block, add a Windows/Linux find for `openssl/ssl.h`, `libssl`/`ssl` and `libcrypto`/`crypto` (Windows paths `3rdparty/openssl/openssl-x64/{include,lib}` and `C:/Program Files/OpenSSL*/`; Linux plain `find_package(OpenSSL REQUIRED)`), a `FATAL_ERROR` naming `-DOPENSSL_ROOT_DIR` when missing, and an `add_library(QorOpenSSL INTERFACE)` wrapping include dirs and libraries. Per W3, prefer the imported `OpenSSL::SSL`/`OpenSSL::Crypto` targets (DLL package) and link those into `QorOpenSSL`; fall back to raw library paths only when imported targets are unavailable, and record which branch configure took.

## Install OpenSSL x64 under 3rdparty

Setup action (user): place an OpenSSL 3.x x64 build — `include/`, `lib/` (import libs) and `bin/` (`libssl-3-x64.dll`, `libcrypto-3-x64.dll`) — at `3rdparty/openssl/openssl-x64/`, mirroring how `3rdparty/angle/angle-x64` is laid out. Prefer a **DLL** build (W3: imported targets make the `$<TARGET_RUNTIME_DLLS>` copies work); a static-only build is accepted but switches the link to the W3 static branch. Provider choice (slproweb, vcpkg export, or self-built) is the user's; the layout is what the find block expects.

## Link the OpenSSL interface into qor_sockets

Edit `src/framework/io/network/CMakeLists.txt:25`: append `QorOpenSSL` to `target_link_libraries(${target} ...)`. This is the only library that gains OpenSSL at this stage.

## Configure and build qor_sockets with OpenSSL

Gate run: configure the tree (expect the find block to report the located include/libs) and build the `qor_sockets` target; success criterion is a clean configure and a linked `qor_sockets` with no unresolved OpenSSL symbols.
