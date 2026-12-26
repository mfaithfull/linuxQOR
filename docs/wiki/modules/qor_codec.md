---
Type: WikiPage
PageType: module
Title: "qor_codec"
Target: qor_codec
Status: current
LastVerified: 2026-12-26
Claims: 5
Summary: "Character codecs and the code-page registry within the text subsystem; 62 implemented pages behind the Mib enum, consumed by qor_text."
Anchors:
  - { kind: in-tree, path: src/qor/essentials/text/codec, symbol: qor_codec, verified: 2026-12-21 }
  - { kind: in-tree, path: src/qor/essentials/text/codec/CMakeLists.txt, symbol: qor_codec, verified: 2026-12-21 }
  - { kind: in-tree, path: src/qor/essentials/text/codec/CMakeLists.txt, anchor: commit:bed4ade0ad6f3d6ef64ee75d1bc6578f8a04c1e4, verified: 2026-12-21 }
  - { kind: in-tree, path: src/qor/essentials/text/codec/CMakeLists.txt, anchor: commit:0071647146b6819c77e7b3bdd5a86bab8c05ddf8, verified: 2026-12-23 }
Sources:
  - hook-bed4ade0ad-qor_codec
  - hook-0071647146-qor_codec
Judges:
  - cmake --build cmakebuild --target qor_codec --parallel 8
---

# qor_codec

Character codecs and the process-wide code-page registry within the text subsystem
(`docs/agent/purposes.md`).

- Its QOR dependencies are `qor_module`, `qor_host` and `qor_reporting`
  (`src/qor/essentials/text/codec/CMakeLists.txt`).
- It carries the Mib enum (`codepagebase.h`), the code page base and registry
  (`codepageregistry.h`, `codepageregistry.cpp`) and the page-entry wiring
  (`codepageregentry.h`, `codepages.cpp`, `codepages.h`).
- 62 code pages are implemented as their own translation units under `codepages/` - the original nine
  (c, ascii, utf8, utf16, utf32, isolatin1, isolatin2, iso8859-3, iso8859-4) plus 53 more spanning
  ISO-8859 variants, Windows code pages, CJK, KOI8, Macintosh and others; MBCS/DBCS codec logic does
  not exist yet (`src/qor/essentials/text/codec/CMakeLists.txt`).
- It is reached through the parent: `add_subdirectory(codec)` is active
  (`src/qor/essentials/text/CMakeLists.txt`), and `qor_text` links it so the string classes resolve
  codecs through the registry.

## Failure modes

- The file declares no `project()`, so `PROJECT_VERSION_*` come from `src/qor/essentials/text`;
  configuring this directory on its own expands the version defines to nothing
  (`src/qor/essentials/text/codec/CMakeLists.txt`).

## See also

[[qor_module]] [[qor_host]] [[qor_reporting]] [[qor_text]] [[qor_unicode]] [[qor_extracodecs]]