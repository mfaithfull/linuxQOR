---
Type: WikiPage
PageType: module
Title: "qor_bidi"
Target: qor_bidi
Status: current
LastVerified: 2026-12-22
Claims: 6
Summary: "UAX #9 bidirectional resolution raised above qor_unicode: embedding levels, direction control, weak/neutral/isolate resolution, reordering and codepoint mirroring; it links qor_unicode only."
Anchors:
  - { kind: in-tree, path: src/qor/essentials/text/bidi, symbol: qor_bidi, verified: 2026-12-22 }
  - { kind: in-tree, path: src/qor/essentials/text/bidi/CMakeLists.txt, symbol: qor_bidi, verified: 2026-12-22 }
  - { kind: in-tree, path: src/qor/essentials/text/bidi/CMakeLists.txt, anchor: commit:ea424dec4bdb4299b2946be4f1c3fda15bdea202, verified: 2026-12-22 }
Sources:
  - hook-ea424dec4b-qor_bidi
Judges:
  - cmake --build cmakebuild --target qor_bidi --parallel 8
---

# qor_bidi

UAX #9 (tr9-52) bidirectional resolution within the text subsystem: the module that owns embedding
levels, explicit direction control, weak/neutral/isolate resolution, implicit levels, reordering and
codepoint mirroring (`src/qor/essentials/text/bidi/purpose.md`).

- It was raised above `qor_unicode` beside `qor_textsegment`, not below either: it links `qor_unicode`
  only, and nothing links back into it except the test executable
  (`src/qor/essentials/text/bidi/CMakeLists.txt`).
- The library is SHARED and compiles the module-registration TU plus the resolver TU
  (`src/qor/essentials/text/bidi/CMakeLists.txt`).
- It links `qor_module qor_host qor_reporting qor_unicode`; `qor_unicode` is required because the
  resolver reads the `UCDFunctions` adapter - the `BIDI_CLASS` property and `Bidi_Mirroring_Glyph`
  (`src/qor/essentials/text/bidi/CMakeLists.txt`).
- It mirrors `segment/CMakeLists.txt` minus `qor_current`: the resolver reads no current-context state
  (`src/qor/essentials/text/bidi/CMakeLists.txt`).
- It links nothing back into `qor_textsegment`, `qor_textshaping` or `qor_text`, so the bidi resolver
  is a leaf above the segmentation and shaping layers
  (`src/qor/essentials/text/bidi/CMakeLists.txt`).

## Failure modes

- Nothing in `src` links `qor_bidi` yet: the only consumer is the test executable, so a change to the
  resolver is judged by that test, not by a shipped library consumer
  (`src/qor/essentials/text/bidi/purpose.md`).

## See also

[[qor_unicode]] [[qor_textsegment]] [[qor_textshaping]] [[qor_module]] [[qor_host]]