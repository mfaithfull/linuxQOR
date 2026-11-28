---
Type: Plan
Title: "Prove the TLS handshake over loopback"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Generate a self-signed cert and key for the test
    Status: Atomic
    Content:
  - Title: Add the loopback TLS handshake test
    Status: Atomic
    Content:
  - Title: Run the QORTest build and the network suite
    Status: Atomic
    Content:
---

## Goal

A green loopback test proves `SecureSocket` completes a TLS handshake and moves plaintext both ways before any connector work starts.

## Context

- Parent goal: provide a `SecureSocket` class extending `qor::io::network::Socket` inside `qor_sockets` at `src/framework/io/network`, before connector/server work.
- Parent decisions inherited: S1 decorator in `qor_sockets`; S2 OpenSSL 3.x ANGLE-style; S3 wrapper never enrolled, inner socket only; S4 `TlsConfig` value object; S5 connector design-only. Contract C1/C2 and transform T1/T2 from the sibling plans apply.
- Sibling titles: Wire OpenSSL into the build; Define the TlsConfig and SecureSocket contract; Implement the SecureSocket TLS transform; Record the connector integration design.
- Test host: the `QORTest` executable (`test/CMakeLists.txt:5`) already compiles `platform/test_network.cpp` (`:69`) and links `qor_sockets` + `win/linqor_sockets` (`:94`, `:106`), with the `$<TARGET_RUNTIME_DLLS>` copy (`:109-116`) shipping the OpenSSL DLLs — but only when the find block exposed imported DLL targets (W3); with a static OpenSSL there is nothing to copy, and with raw-path libraries an explicit copy command must be added to `test/CMakeLists.txt`.
- Harness: `src/qor/tdd/tdd.h` — `qor_pp_test_suite_case(NetworkTestSuite, name)` + `qor_pp_assert_that(...)`; the existing `NetworkTestSuite` in `test/platform/test_network.cpp:50-57` guards on `qor::ImplementsSockets()`. D8: no ctest — the suite runs inside `QORTest`.

## Decisions

- P1: The test lives in `test/platform/test_network.cpp` as new `NetworkTestSuite` cases (or a sibling `test_securesocket.cpp` added to `test/CMakeLists.txt:69` if the file grows), using a loopback listener on an ephemeral port, one thread accept+handshake, the test thread connect+handshake.
- P2: The cert is a checked-in self-signed pair under `test/data/` (the folder already holds fixtures), generated once by an `openssl req -x509 -newkey rsa:2048 -nodes` command recorded in the test's comment; client verification is off for the loopback case.

## Generate a self-signed cert and key for the test

Run `openssl req -x509 -newkey rsa:2048 -keyout test/data/tls/key.pem -out test/data/tls/cert.pem -days 3650 -nodes -subj "/CN=localhost"` and commit both files; record the command in the test source comment so the fixture is reproducible.

## Add the loopback TLS handshake test

New `qor_pp_test_suite_case`s in `test/platform/test_network.cpp` per P1: server `SecureSocket` bind/listen/accept on 127.0.0.1, client `SecureSocket` connect, assert `IsHandshaked()` and negotiated ALPN `http/1.1` on both ends, echo a plaintext string through both, assert `Shutdown` closes cleanly; add the file to `test/CMakeLists.txt` only if a sibling file is used.

## Run the QORTest build and the network suite

Gate run: build `QORTest` and execute it; success criterion is the network suite green including the new TLS cases, with the OpenSSL DLLs present beside the executable (or OpenSSL statically linked into `qor_sockets`, per W3).
