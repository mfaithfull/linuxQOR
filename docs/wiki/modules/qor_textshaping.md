---
Type: WikiPage
PageType: module
Title: "qor_textshaping"
Target: qor_textshaping
Status: current
LastVerified: 2026-12-22
Claims: 6
Summary: "Text layout and shaping for display; configured in the parent and built SHARED from the ported OpenType engine, taking qor_unicode and the carved-out qor_textsegment as data dependencies."
Anchors:
  - { kind: in-tree, path: src/qor/essentials/text/shaping, symbol: qor_textshaping, verified: 2026-11-16 }
  - { kind: in-tree, path: src/qor/essentials/text/shaping/CMakeLists.txt, symbol: qor_textshaping, verified: 2026-11-16 }
  - { kind: in-tree, path: src/qor/essentials/text/shaping/CMakeLists.txt, anchor: commit:2312486c3d54049a45f757066d69a4ef18afcafd, verified: 2026-12-15 }
  - { kind: in-tree, path: src/qor/essentials/text/shaping/CMakeLists.txt, anchor: commit:e3874f31b21e2a32d25cc4b3570f7e216d22627b, verified: 2026-12-17 }
  - { kind: in-tree, path: src/qor/essentials/text/shaping/CMakeLists.txt, anchor: commit:b9071464b0fe72473d32286e6b80835c340007c0, verified: 2026-12-21 }
Sources:
  - hook-2312486c3d-qor_textshaping
  - hook-e3874f31b2-qor_textshaping
  - hook-b9071464b0-qor_textshaping
Judges:
  - cmake --build cmakebuild --target qor_textshaping --parallel 8
---

# qor_textshaping

Text layout and shaping for display, part of the text subsystem: UTF to UCS4 code points for glyph
lookup (`docs/agent/purposes.md`).

- The target is declared (`src/qor/essentials/text/shaping/CMakeLists.txt`) and its sources are on
  disk, so the declaration in `docs/agent/repo_map.md` is true of the source tree.
- It is configured: `add_subdirectory(shaping)` is active in the parent, so the project file is
  generated and the judge runs (`src/qor/essentials/text/CMakeLists.txt`).
- The library is SHARED and compiles the module-registration TU plus the converted per-header TUs
  and the interface wrapper TUs; the drift driver compiles the same converted sources, so the two
  cannot drift apart (`src/qor/essentials/text/shaping/CMakeLists.txt`).
- It takes `qor_unicode` as a data dependency (Step E seam) and links the carved-out segmentation
  module `qor_textsegment`, linking `qor_module qor_host qor_reporting qor_current
  qor_textsegment qor_unicode` (`src/qor/essentials/text/shaping/CMakeLists.txt`).
- Its version defines come from the parent scope - the file declares no `project()` of its own - so
  it expands correctly only as a subdirectory of `src/qor/essentials/text`
  (`src/qor/essentials/text/shaping/CMakeLists.txt`).

## Failure modes

- The folder also declares reference-only targets - `qor_textshaping_reference` (STATIC), the golden
  and ported drift drivers, and four UCD analysis executables - none of which the shipped module
  links (`src/qor/essentials/text/shaping/CMakeLists.txt`).

## See also

[[qor_module]] [[qor_host]] [[qor_reporting]] [[qor_current]] [[qor_unicode]]
