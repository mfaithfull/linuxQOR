---
Type: WikiPage
PageType: module
Title: "qor_textsegment"
Target: qor_textsegment
Status: current
LastVerified: 2026-12-26
Claims: 6
Summary: "The UAX #29/#14 text segmentation subsystem carved out of qor_textshaping: break engine, classification machines, text-property guesser, tables and segment-owned vocabulary; qor_text and qor_textshaping both link it."
Anchors:
  - { kind: in-tree, path: src/qor/essentials/text/segment, symbol: qor_textsegment, verified: 2026-12-22 }
  - { kind: in-tree, path: src/qor/essentials/text/segment/CMakeLists.txt, symbol: qor_textsegment, verified: 2026-12-22 }
  - { kind: in-tree, path: src/qor/essentials/text/segment/CMakeLists.txt, anchor: commit:5426ce0841317b2e85a5990ce2d27c08ab0001f3, verified: 2026-12-22 }
  - { kind: in-tree, path: src/qor/essentials/text/segment/CMakeLists.txt, anchor: commit:bb2466bbf330247c9670440ca813696623edb2ab, verified: 2026-12-22 }
Sources:
  - hook-5426ce0841-qor_textsegment
  - hook-bb2466bbf3-qor_textsegment
Judges:
  - cmake --build cmakebuild --target qor_textsegment --parallel 8
---

# qor_textsegment

The lower-layer text segmentation subsystem of the text subsystem: the UAX #29 grapheme/word/line
break engine, the grapheme and syllabic classification machines, the text-property guesser, the
segmentation tables and the segment-owned vocabulary (`src/qor/essentials/text/segment/purpose.md`).

- It was carved out of `qor_textshaping` under decision D-1 (`docs/qor_text_opportunities.md`,
  21 Dec 2026): the break engine, classification machines, text-property guesser, tables and
  segment-owned vocabulary moved into this module, and `qor_textshaping` links it because its engine
  calls the break engine (`src/qor/essentials/text/segment/CMakeLists.txt`).
- The library is SHARED and compiles the module-registration TU plus the classification, break-engine,
  break-entry, text-property, table and shape-breaking TUs
  (`src/qor/essentials/text/segment/CMakeLists.txt`).
- It links `qor_module qor_host qor_reporting qor_unicode`; `qor_unicode` is required because
  `tables.cpp` reads the `TSUnicodeUCD` adapter and `definitions.h` pulls `scripts_ts.h`
  (`src/qor/essentials/text/segment/CMakeLists.txt`).
- It is the module boundary for String-level segmentation: the accepted topology is
  `qor_unicode <- qor_textsegment <- qor_textshaping` and `qor_text <- qor_textsegment`, and the Group
  A String-level features (titlecase, grapheme iteration, words, line breaks) land on this seam
  (`src/qor/essentials/text/segment/purpose.md`).
- `qor_text` links it as the String-level segmentation seam, and the seam is acyclic - segment links
  nothing back into text (`src/qor/essentials/text/CMakeLists.txt`).

## Failure modes

- The segmentation vocabulary is segment-owned, not shaping-owned: break flags, directions, line/word/
  grapheme break classes and break state live here, so a consumer that needs them must link
  `qor_textsegment`, not `qor_textshaping` (`src/qor/essentials/text/segment/purpose.md`).

## See also

[[qor_unicode]] [[qor_text]] [[qor_textshaping]] [[qor_module]] [[qor_host]]