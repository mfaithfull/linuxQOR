---
Type: WikiPage
PageType: module
Title: "qor_unicode"
Target: qor_unicode
Status: current
LastVerified: 2026-12-26
Claims: 5
Summary: "Unicode and UTF handling inside the text subsystem; a configured text subdirectory carrying the Unicode Character Database data and the script vocabulary."
Anchors:
  - { kind: in-tree, path: src/qor/essentials/text/unicode, symbol: qor_unicode, verified: 2026-11-16 }
  - { kind: in-tree, path: src/qor/essentials/text/unicode/CMakeLists.txt, symbol: qor_unicode, verified: 2026-11-16 }
  - { kind: in-tree, path: src/qor/essentials/text/unicode/CMakeLists.txt, anchor: commit:2312486c3d54049a45f757066d69a4ef18afcafd, verified: 2026-12-15 }
  - { kind: in-tree, path: src/qor/essentials/text/unicode/CMakeLists.txt, anchor: commit:97b512aa61c03a6607920ca5579e6e224457648d, verified: 2026-12-16 }
  - { kind: in-tree, path: src/qor/essentials/text/unicode/CMakeLists.txt, anchor: commit:9f7fe4db808a99a744620f7fd354cecd84ef7ce0, verified: 2026-12-17 }
  - { kind: in-tree, path: src/qor/essentials/text/unicode/CMakeLists.txt, anchor: commit:b9071464b0fe72473d32286e6b80835c340007c0, verified: 2026-12-21 }
  - { kind: in-tree, path: src/qor/essentials/text/unicode/CMakeLists.txt, anchor: commit:de516fd39de5cd5c7ea0b78eedc97482ff6f0937, verified: 2026-12-23 }
Sources:
  - hook-2312486c3d-qor_unicode
  - hook-97b512aa61-qor_unicode
  - hook-9f7fe4db80-qor_unicode
  - hook-b9071464b0-qor_unicode
  - hook-de516fd39d-qor_unicode
Judges:
  - cmake --build cmakebuild --target qor_unicode --parallel 8
---

# qor_unicode

Unicode and UTF handling within the text subsystem (`docs/agent/purposes.md`).

- Its QOR dependencies are `qor_module`, `qor_host`, `qor_reporting` and `qor_current`
  (`src/qor/essentials/text/unicode/CMakeLists.txt`).
- It is six translation units: the umbrella `qor_unicode.cpp`, `ucdfunctions.cpp`, `fullcase.cpp`,
  `decimal.cpp`, `collation.cpp` and the script vocabulary `scripts_ts.cpp`
  (`src/qor/essentials/text/unicode/CMakeLists.txt`).
- Its character data is the Unicode Character Database v18.0.0: 44 files under `ucd/` -
  UnicodeData.txt, DerivedCoreProperties.txt, CaseFolding.txt, Scripts.txt and the rest of the set
  (`src/qor/essentials/text/unicode/ucd`, `commit:97b512aa61`).
- It is reached through the parent: `add_subdirectory(unicode)` is active
  (`src/qor/essentials/text/CMakeLists.txt`).

## Failure modes

- The file declares no `project()`, so `PROJECT_VERSION_*` come from `src/qor/essentials/text`;
  configuring this directory on its own expands the version defines to nothing
  (`src/qor/essentials/text/unicode/CMakeLists.txt`).

## See also

[[qor_module]] [[qor_host]] [[qor_reporting]] [[qor_current]]