---
Type: WikiPage
PageType: module
Title: "qor_text"
Target: qor_text
Status: current
LastVerified: 2026-12-17
Claims: 5
Summary: "String classes for UTF-8, UTF-16 and UCS4 plus code-page encodings; qor::String is UTF8String."
Anchors:
  - { kind: in-tree, path: src/qor/essentials/text, symbol: qor_text, verified: 2026-12-06 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, symbol: qor_text, verified: 2026-12-06 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, anchor: commit:e22bfa2c1df676c76c0497874594c60af05b3270, verified: 2026-12-06 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, anchor: commit:2312486c3d54049a45f757066d69a4ef18afcafd, verified: 2026-12-15 }
  - { kind: in-tree, path: src/qor/essentials/text/CMakeLists.txt, anchor: commit:a5f6d824bec1a0540254ca512448c5040c745d17, verified: 2026-12-16 }
Sources:
  - hook-e22bfa2c1d-qor_text
  - hook-2312486c3d-qor_text
  - hook-a5f6d824be-qor_text
Judges:
  - cmake --build cmakebuild --target qor_text --parallel 8
---

# qor_text

String classes for UTF-8, UTF-16 and UCS4 plus the code-page encodings, with the operations
implemented once on AbstractString via iterators; `qor::String` is UTF8String
(`docs/agent/purposes.md`).

- Its QOR dependencies are `qor_module`, `qor_host`, `qor_reporting` and `qor_unicode`
  (`src/qor/essentials/text/CMakeLists.txt`).
- Each code page is its own translation unit under `codepage/codepages` - c, ascii, utf8, utf16, utf32,
  isolatin1, isolatin2, iso8859-3, iso8859-4 - registered through `codepageregistry.cpp`
  (`src/qor/essentials/text/CMakeLists.txt`).
- The UTF-8 lead-byte length table is shared, not local: `codepage/codepages/utf8table.h` carries
  `constexpr uint8_t codepoint_decoded_length[256]` (`:12`), and `utf8.cpp` (`:8`),
  `iterators/utf8iterator.h`, and downstream UTF-8 decoders such as `qor_unicodetextfilter`
  (`textfilter.cpp:9`, read at `:347`) all include the one table.
- The target is the parent of two subdirectories and the switch between them is one comment
  character wide (`src/qor/essentials/text/CMakeLists.txt`).

## Failure modes

- `add_subdirectory(shaping)` is commented out, so `qor_textshaping` is not configured by this tree
  and only `qor_unicode` is built (`src/qor/essentials/text/CMakeLists.txt`).
- The buildnumber rule, shared by every target that includes `cmake/updatebuildnumber.cmake`.

## See also

[[qor_module]] [[qor_host]] [[qor_reporting]] [[qor_unicode]]