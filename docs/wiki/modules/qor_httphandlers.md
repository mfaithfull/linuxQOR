---
Type: WikiPage
PageType: module
Title: "qor_httphandlers"
Target: qor_httphandlers
Status: current
LastVerified: 2026-11-30
Claims: 8
Summary: "Small shared handler library: StaticContentHandler maps a URL mount to a filesystem root, rejects traversal, resolves directories to index.html, and answers with a streamed HTTPBodySource; the example httpserver and QORTestStaticContent consume it."
Anchors:
  - { kind: in-tree, path: src/components/httphandlers, symbol: qor_httphandlers, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/httphandlers/CMakeLists.txt, symbol: qor_httphandlers, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/httphandlers/CMakeLists.txt, anchor: commit:eb1d9fe833ddd44ca1362cfe5b17254077903f2f, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/httphandlers/staticcontent.h, symbol: StaticContentHandler, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/httphandlers/staticcontent.cpp, symbol: StaticContentHandler::Handle, verified: 2026-11-30 }
  - { kind: in-tree, path: examples/advanced/httpserver/CMakeLists.txt, symbol: qor_httphandlers, verified: 2026-11-30 }
  - { kind: in-tree, path: test/components/httphandlers/CMakeLists.txt, symbol: qor_httphandlers, verified: 2026-11-30 }
Sources:
  - hook-eb1d9fe833-qor_httphandlers
Judges:
  - cmake --build cmakebuild --target qor_httphandlers --parallel 8
---

# qor_httphandlers

Configured at `src/components/httphandlers/CMakeLists.txt:1`; the judge command is
`cmake --build cmakebuild --target qor_httphandlers --parallel 8`. The target is a two-TU
shared library: `qor_httphandlers.cpp` and `staticcontent.cpp` (`CMakeLists.txt:3`), linked
against `qor_module qor_host qor_current qor_sync qor_injection qor_http` (`:13`).

- Bootstrap: 15 lines, `ThisModule` returns a static Module "Querysoft Open Runtime: HTTP
  Handlers Module" (`qor_httphandlers.cpp:11-14`).
- `StaticContentHandler` implements `IHTTPHandler` (`staticcontent.h:23-33`) with a mount
  prefix and filesystem root (`:37-38`).
- `Handle` strips the mount, percent-decodes the remainder, and rejects backslash, colon,
  leading `//`, and `..` segments with 404 (`staticcontent.cpp:85-130`).
- A directory resolves to `index.html`; a non-regular file or failed size lookup answers 404
  (`:132-149`).
- A hit answers 200 with an extension-derived `Content-Type` and an `HTTPBodySource` carrying
  the file path and declared size (`:151-154`).
- Consumers: `examples/advanced/httpserver/CMakeLists.txt:18` links `qor_httphandlers`, and
  `main.cpp:52` and `:57` register `StaticContentHandler("/", webroot)` on the plain and TLS
  protocols; `test/components/httphandlers/CMakeLists.txt:9` links it for `QORTestStaticContent`.

## Failure modes

- A mount that does not end in `/` must match at a `/` boundary, so `/static` does not claim
  `/staticfoo` (`staticcontent.cpp:94-101`).
- The handler trusts the declared size for `Content-Length`; if the file changes after
  `file_size`, the streamed body can disagree with the header (`staticcontent.cpp:144-154`).

## See also

[[qor_http]] [[qor_netserver]] [[qor_uri]]
