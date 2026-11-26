---
Type: WikiPage
PageType: module
Title: "qor_uri"
Target: qor_uri
Status: current
LastVerified: 2026-11-26
Claims: 20
Summary: "Implemented URI value type and builder in qor::components::protocols: 7 translation units, 26 green URI tests, and qor_resources now builds resource URIs through URIBuilder."
Sources:
  - hook-47cf4543b5-qor_uri
Anchors:
  - { kind: in-tree, path: src/components/protocols/uri, symbol: qor_uri, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/CMakeLists.txt, anchor: commit:47cf4543b5968d12fffc4ca013cac05b8d01a4a5, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/CMakeLists.txt, symbol: qor_uri, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/uri.h, symbol: URI, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/uri.cpp, symbol: URI::GetComponents, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/uribuilder.h, symbol: URIBuilder, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/uribuilder.cpp, symbol: URIBuilder::Build, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/urivocabulary.h, symbol: URIComponents, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/status.md, symbol: qor_uri, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/qor_uri.cpp, symbol: ThisModule, verified: 2026-11-26 }
  - { kind: in-tree, path: test/uri/test_uri.cpp, symbol: canBuildAbsoluteHttpUri, verified: 2026-11-26 }
  - { kind: in-tree, path: test/uri/CMakeLists.txt, symbol: QORTestURI, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/resource.h, symbol: m_URIBuilder, verified: 2026-11-26 }
Judges:
  - cmake --build cmakebuild --target qor_uri --parallel 8
  - cmakebuild/test/uri/Debug/QORTestURI.exe
---

# qor_uri

`cmake --build cmakebuild --target qor_uri --parallel 8` exits 0 and
links `cmakebuild/src/components/protocols/uri/Debug/qor_uri.dll`.
`src/components/protocols/CMakeLists.txt:2` adds the folder, and the target
builds a URI value type, a builder, and the helper classes that the value
type uses.

- **Folder:** 17 files and 1647 physical lines; `CMakeLists.txt` builds 7
  translation units and links 6 `qor_` libraries.
- **Namespace:** `uri.h` opens `qor::components::protocols`, matching the
  sibling protocol folders and the test's `using namespace`.
- **State:** `URI` stores scheme, user info, host, port, path, query,
  fragment, kind, and authority presence as private members.
- **Behaviour:** `ToString`, `GetComponents`, `GetAuthority`,
  `MakeRelativeUri`, `MakeRelative`, `IsBaseOf`, `Equals`, and `GetHashCode`
  operate on those members rather than returning empty strings.
- **Builder:** `URIBuilder` exposes seven setters and `Build`, which
  validates scheme and port, escapes components, removes dot segments, and
  chooses absolute or relative kind.
- **Vocabulary:** `urivocabulary.h` owns `URIKind`, `URIFormat`,
  `URIHostNameType`, `URIComponentRole`, `URIComponents`,
  `URICreationOptions`, and the scheme constants used by the helpers.
- **Helpers:** `URIScheme`, `URIHost`, `URIPath`, and `URIEscaper` provide
  scheme normalization, host typing, path normalization, and percent
  escaping for the value type.
- **Tests:** `QORTestURI` builds from `test/uri/CMakeLists.txt` and runs 26
  `qor_pp_test_case` cases green from `cmakebuild/test/uri/Debug/QORTestURI.exe`.
- **Consumer:** `qor_resources` links `qor_uri`, and `Resource` holds a
  `components::protocols::URIBuilder` that resource subclasses configure
  with schemes such as `font`, `json`, `path`, and `yaml`.
- **No string parser:** `URI` has no constructor from a URI string and no
  `Parse` entry point; construction is from a `URIBuilder` or from a
  base/reference pair.
- **HTTP still owns request URIs:** `HTTPRequest::GetURI()` returns
  `std::string` and still carries the TODO for a proper URI object, while
  the server request parser keeps its own URI form nodes.
- **Unused options:** `URICreationOptions` is declared in
  `urivocabulary.h` and has no use in the folder's sources.
- **Link line vs includes:** the link line names `qor_module`, `qor_host`,
  `qor_current`, `qor_sync`, `qor_injection`, and `qor_parser`, but the
  folder's sources include only `qor_module` among them.
- **Index drift:** `docs/agent/repo_map.md` gives the `qor_uri` row five
  dependencies and omits `qor_parser`, while the CMake link line names six.
- **Template debt:** `docs/agent/add_module.md` still points new modules at
  `qor_uri` as a CMake template, so the target's shape is teaching material
  as well as a library.

## Open gaps

- String parsing is not part of this target: the HTTP request parser still
  parses Request-URI forms, and `qor_uri` only builds and formats URIs from
  parts.
- `URICreationOptions` is present but unused, so canonicalization options
  are vocabulary rather than behaviour.
- Host handling is limited to typing, lowercasing, bracketing, and loopback
  checks; it does not claim IDN or full normalized-host behaviour.
- The generated dependency row trails the CMake link line, so a reader of
  `repo_map.md` sees the old five-library shape.
- The module template in `add_module.md` copies the current CMake shape,
  which is useful for wiring but does not teach the missing string parser.

## See also

[[qor_module]] [[qor_host]] [[qor_current]] [[qor_sync]]
[[qor_injection]] [[qor_parser]] [[qor_resources]] [[qor_http]]
[[qor_pipeline]]
