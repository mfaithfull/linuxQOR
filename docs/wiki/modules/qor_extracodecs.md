---
Type: WikiPage
PageType: module
Title: "qor_extracodecs"
Target: qor_extracodecs
Status: current
LastVerified: 2026-12-26
Claims: 5
Summary: "Legacy character codecs outside qor_codec: 128 IBM PC/DOS, IBM EBCDIC, Adobe and ISO-IR national pages across three source tiers; optional-link registration semantics."
Anchors:
  - { kind: in-tree, path: src/qor/essentials/text/extracodecs, symbol: qor_extracodecs, verified: 2026-12-26 }
  - { kind: in-tree, path: src/qor/essentials/text/extracodecs/CMakeLists.txt, symbol: qor_extracodecs, verified: 2026-12-26 }
  - { kind: in-tree, path: src/qor/essentials/text/extracodecs/CMakeLists.txt, anchor: commit:50e2b1ba24c3535ccbebe9486115a3518551b54c, verified: 2026-12-26 }
Sources:
  - hook-50e2b1ba24-qor_extracodecs
Judges:
  - cmake --build cmakebuild --target qor_extracodecs --parallel 8
---

# qor_extracodecs

Legacy character codecs that live outside `qor_codec`: the IBM PC/DOS, IBM EBCDIC, Adobe and ISO-IR
national pages drawn from three checked source tiers (Unicode MAPPINGS, icu-data, RFC 1345)
(`src/qor/essentials/text/extracodecs/purpose.md`).

- 128 of the 131 INCLUDE Mibs are implemented: 16 Tier 1 Unicode MAPPINGS from family F1 (IBM
  PC/DOS), 4 Tier 1 Unicode MAPPINGS from family F2 (IBM EBCDIC clean), 2 Tier 1 Unicode MAPPINGS
  from family F6 (Adobe/DTP), 53 Tier 2 icu-data from family F3 (IBM EBCDIC/CCSID), and 53 Tier 3
  RFC 1345 derivation from family F7 (obsolete ISO-IR national single-byte codecs)
  (`src/qor/essentials/text/extracodecs/purpose.md`).
- Optional-link semantics (CP-2): the code page instances and their registry entries are static
  initialisers inside the shared library, so they register only when `qor_extracodecs` is linked or
  loaded. A consumer that links the module gets the legacy codecs registered; a consumer that does
  not sees those Mib values present in the enum but unregistered, and `GetCodePage(Mib)` returns an
  empty `AnyObject` (`src/qor/essentials/text/extracodecs/purpose.md`).
- Its QOR dependencies are `qor_module`, `qor_host`, `qor_reporting` and `qor_codec` - it links
  `qor_codec` because it registers into the same code-page registry
  (`src/qor/essentials/text/extracodecs/CMakeLists.txt`).
- The library is SHARED and compiles the module-registration TU plus 128 code-page TUs under
  `codepages/` (`src/qor/essentials/text/extracodecs/CMakeLists.txt`).

## Failure modes

- The 3 DEFER Mibs (NATS-SEFI-ADD Mib 32, NATS-DANO-ADD Mib 34, ISO_2033-1983 Mib 73) are known
  deliberate gaps recorded in `src/qor/essentials/text/qor_codec_plan_4.md`; they are not bugs
  (`src/qor/essentials/text/extracodecs/purpose.md`).

## See also

[[qor_codec]] [[qor_module]] [[qor_host]] [[qor_reporting]]