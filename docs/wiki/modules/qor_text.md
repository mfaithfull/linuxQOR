---
Type: WikiPage
PageType: module
Title: "qor_text"
Target: qor_text
Status: current
LastVerified: 2026-12-26
Claims: 6
Summary: "String classes for UTF-8, UTF-16 and UCS4 plus code-page encodings; qor::String is UTF8String."
Anchors:
  - { kind: in-tree, path: src/qor/essentials/text, symbol: qor_text, verified: 2026-12-06 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, symbol: qor_text, verified: 2026-12-06 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, anchor: commit:e22bfa2c1df676c76c0497874594c60af05b3270, verified: 2026-12-06 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, anchor: commit:2312486c3d54049a45f757066d69a4ef18afcafd, verified: 2026-12-15 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, anchor: commit:a5f6d824bec1a0540254ca512448c5040c745d17, verified: 2026-12-16 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, anchor: commit:04b9a8932055e99c909721b4cd87125a750de8bc, verified: 2026-12-18 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, anchor: commit:bed4ade0ad6f3d6ef64ee75d1bc6578f8a04c1e4, verified: 2026-12-21 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, anchor: commit:bb2466bbf330247c9670440ca813696623edb2ab, verified: 2026-12-22 }
Sources:
  - hook-e22bfa2c1d-qor_text
  - hook-2312486c3d-qor_text
  - hook-a5f6d824be-qor_text
  - hook-04b9a89320-qor_text
  - hook-bed4ade0ad-qor_text
  - hook-bb2466bbf3-qor_text
Judges:
  - cmake --build cmakebuild --target qor_text --parallel 8
---

# qor_text

String classes for UTF-8, UTF-16 and UCS4 plus the code-page encodings, with the operations
implemented once on AbstractString via iterators; `qor::String` is UTF8String
(`docs/agent/purposes.md`).

- Its QOR dependencies are `qor_module`, `qor_host`, `qor_reporting`, `qor_unicode`, `qor_codec` and
  the carved-out `qor_textsegment` (`src/qor/essentials/text/CMakeLists.txt`).
- Each code page is its own translation unit under `codec/codepages` - c, ascii, utf8, utf16, utf32,
  isolatin1, isolatin2, iso8859-3, iso8859-4 - registered through `codepageregistry.cpp` in the
  `qor_codec` module (`src/qor/essentials/text/codec/CMakeLists.txt`).
- The UTF-8 lead-byte length table is shared, not local: `codec/codepages/utf8table.h` carries
  `constexpr uint8_t codepoint_decoded_length[256]` (`:12`), and `utf8.cpp` (`:8`),
  `iterators/utf8iterator.h`, and downstream UTF-8 decoders such as `qor_unicodetextfilter`
  (`textfilter.cpp:9`, read at `:347`) all include the one table.
- The target is the parent of six subdirectories - `shaping`, `unicode`, `codec`, `extracodecs`,
  `segment` and `bidi` - all configured (`src/qor/essentials/text/CMakeLists.txt`).

## Failure modes

- `add_subdirectory(shaping)` is active, so `qor_textshaping` is configured by this tree but is not
  linked by `qor_text`; the library links `qor_module qor_host qor_reporting qor_unicode qor_codec
  qor_textsegment`, so shaping is a configured sibling while `qor_textsegment` is the linked
  segmentation seam (`src/qor/essentials/text/CMakeLists.txt`).
- The buildnumber rule, shared by every target that includes `cmake/updatebuildnumber.cmake`.

## See also

[[qor_module]] [[qor_host]] [[qor_reporting]] [[qor_unicode]] [[qor_extracodecs]]