---
Type: WikiPage
PageType: module
Title: "qor_resources"
Target: qor_resources
Status: current
LastVerified: 2026-11-26
Claims: 13
Summary: "Async resource manager behind the ResourceHub Feature; widest qor_ link line in src, and its Font path parses a font and drops the object."
Sources:
  - hook-3d36b712e2-qor_resources
  - hook-07a6485b94-qor_resources
  - hook-f80b0c56a2-qor_resources
  - hook-51474d6909-qor_resources
Anchors:
  - { kind: in-tree, path: src/framework/data/resources, symbol: qor_resources, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/CMakeLists.txt, symbol: qor_resources, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/CMakeLists.txt, anchor: commit:f80b0c56a2664c7a38e9eee27a3676d3918752aa, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/CMakeLists.txt, anchor: commit:07a6485b94d9070fe1ead8316df67cc226907b8c, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/CMakeLists.txt, anchor: commit:51474d6909255267e585522e5fd178cb7db89c73, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/manager.cpp, symbol: ResourceManager::Start, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/manager.cpp, symbol: AppBuilder, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/manager.cpp, anchor: commit:3d36b712e2dfd5ade9d025c25e721591589c3d37, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/resourcehub.h, symbol: ResourceHub, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/resourcehub.cpp, symbol: QOR_PP_IMPLEMENTS_RESOURCEHUB, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/qor_resources.cpp, symbol: ThisModule, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/resource.h, symbol: m_URIBuilder, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/resource.cpp, symbol: Resource::URI, verified: 2026-11-26 }
  - { kind: in-tree, path: src/components/protocols/uri/uribuilder.h, symbol: URIBuilder, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/pathresource.cpp, symbol: Path::Name, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/pathresource.cpp, symbol: Path::Claim, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/pathresource.cpp, symbol: AppBuilder, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/pathresource.cpp, anchor: commit:3d36b712e2dfd5ade9d025c25e721591589c3d37, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/fileresource.cpp, symbol: File::Name, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/json/jsonresource.cpp, symbol: JSON::Name, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/json/jsonresource.cpp, symbol: JSON::Locate, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/yaml/yamlresource.cpp, symbol: YAML::Name, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/yaml/yamlresource.cpp, symbol: YAML::Locate, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/font/fontresource.cpp, symbol: Font::Name, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/font/fontresource.cpp, symbol: Font::Claim, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/font/fontresource.h, symbol: m_object, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/font/reader.h, symbol: TTFReader, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/types/font/reader.cpp, symbol: qor, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/image/CMakeLists.txt, symbol: qor_image, verified: 2026-11-26 }
  - { kind: in-tree, path: examples/experimental/resourced/CMakeLists.txt, symbol: qor_resources, verified: 2026-11-26 }
  - { kind: in-tree, path: src/platform/os/linux/ui/x/xresources/CMakeLists.txt, symbol: linqor_resources, verified: 2026-11-26 }
  - { kind: in-tree, path: docs/agent/repo_map.md, symbol: qor_resources, verified: 2026-11-26 }
  - { kind: in-tree, path: docs/agent/repo_map.md, symbol: qor_image, verified: 2026-11-26 }
  - { kind: in-tree, path: docs/agent/purposes.md, symbol: qor_resources, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/data/resources/purpose.md, symbol: ResourceHub, verified: 2026-11-26 }
  - { kind: in-tree, path: src/configuration/configuration.h, symbol: qor_pp_module_will_provide, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/app/role/getfeature.h, symbol: QOR_PP_H_ROLE_GETFEATURE, verified: 2026-11-26 }
  - { kind: in-tree, path: src/framework/app/application/builder.h, symbol: AppBuilder, verified: 2026-11-26 }
  - { kind: in-tree, path: test/pipeline/CMakeLists.txt, symbol: QORTestPipelines, verified: 2026-11-26 }
  - { kind: in-tree, path: test/pipeline/testttfreader.cpp, symbol: qor::res::ttf::Reader, verified: 2026-11-26 }
Judges:
  - cmake --build cmakebuild --target qor_resources --parallel 8
---

# qor_resources

"Async general resource manager: discovery, unique ID, classification, parsing -> validated in-memory
objects; offloaded to background task. Use ResourceHub Feature + Paths/FileIndexes/Claimer."
(`docs/agent/purposes.md`). Built SHARED from eleven translation units at version 0.0.2
(`src/framework/data/resources/CMakeLists.txt`).

- Its link line names 19 `qor_` targets - the widest in `src`, measured over the 166
  `target_link_libraries(${target} ...)` lines in the 207 `CMakeLists.txt` under `src`. The next
  widest is `src/components/io/network/server` at 14. `docs/agent/repo_map.md` lists 6 of those 19:
  `qor_module qor_thread qor_sync qor_platform qor_error qor_filesystem`. Absent from the row:
  `qor_application qor_signals qor_log qor_pipeline qor_fileconnector qor_jsondata qor_yaml
  qor_parsersink qor_parser qor_workflow qor_deserializersink qor_serialize qor_uri`.
- The link line names `qor_uri`, and `resource.h` includes `src/components/protocols/uri/uribuilder.h`
  and stores a `components::protocols::URIBuilder` member. `Resource::URI()` returns
  `m_URIBuilder.Build().ToString()`; `Font::Name()`, `JSON::Name()`, `Path::Name()`, and `YAML::Name()`
  set schemes `font`, `json`, `path`, and `yaml` before calling the base `Name()`. `File::Name()` still
  only comments about `file://` and host/path construction and does not set a scheme in that method.
- `add_subdirectory(image)` builds sibling `qor_image` from three translation units and eight `qor_`
  targets. `docs/agent/repo_map.md` gives `qor_image` the same six dependencies as `qor_resources`, so
  the row is not a complete dependency list for either target.
- Almost nothing consumes it: one `CMakeLists.txt` links it, `examples/experimental/resourced`, for two
  platform-specific targets. Grepping the name also finds
  `src/platform/os/linux/ui/x/xresources/CMakeLists.txt`, but that is `linqor_resources` - a substring
  collision, not a consumer.
- The purposes line's "ResourceHub Feature" is literal C++: `ResourceHub : public app::IFeature, public
  ResourceManager` (`src/framework/data/resources/resourcehub.h`) - the feature contract is
  [[qor_role]]'s `app::IFeature`. `ResourceManager` derives from `SlotBase` and `manager.h` includes
  `src/framework/event/signals/slotbase.h`; `Resource` derives from `SignalBase` and `resource.h`
  includes `src/framework/event/signals/signal.h`. `qor_signals` is one of the 13 names the repo_map row
  omits.
- `qor_pp_module_will_provide(QOR_RESOURCES, ResourceHub)` (`resourcehub.h`) is 1 of 16 appearances of
  that macro in 12 files, and `src/configuration/configuration.h` expands it to
  `namespace qor{ bool qor_pp_module_interface(_M) qor_pp_cat(Implements,_X)(); }` - the same
  declaration the header hand-writes above it behind `#ifndef QOR_PP_IMPLEMENTS_RESOURCEHUB`.
  `resourcehub.cpp` is the one file that `#define`s that macro.
- `purpose.md` is 167 words, 4th longest of the 31 under `src/framework`, and it still reads as a
  design note rather than a contract: "Writing custom per resource code is tiresome and error prone"
  (`src/framework/data/resources/purpose.md`).
- Both reader headers pump with a progress out-param they never read: `TTFReader::ReadDesignator` and
  `TTFReader::operator()` pass `unitsPumped` to `Pipeline::Pump` and `Pipeline::PumpAll`
  (`types/font/reader.h`), and `JSONReader::operator()` does the same (`types/json/reader.h`) - nothing
  in either reader consults the pumped count or the `FlowState` return.

## Failure modes

- `Font::GetObject()` cannot return an object. `fontresource.h` declares
  `ref_of<TTFObject>::type m_object;` and `fontresource.cpp` returns it from `GetObject()`; across the
  two files those are the only mentions of the member - nothing assigns it. `Font::Claim()` calls the
  reader and drops the result into `auto result` without reading it again
  (`src/framework/data/resources/types/font/fontresource.cpp`), under its own comment "Parse the file
  fully and extract the TTFObject(s) from it."
- The producer is broken too, so the call site is not the only fix. `TTFReader::operator()` computes
  `auto ttfState = sink.GetObject();` and then `return ref_of<TTFObject>::type();`
  (`src/framework/data/resources/types/font/reader.h`) - an empty ref on the only path. The JSON and
  YAML siblings show what was meant: `JSON::Locate()` and `YAML::Locate()` assign the reader result to
  `m_object` and gate on `if(m_object.IsNotNull())`
  (`src/framework/data/resources/types/json/jsonresource.cpp`,
  `src/framework/data/resources/types/yaml/yamlresource.cpp`).
- Nothing tests the reader this folder ships. The one test named for it,
  `test/pipeline/testttfreader.cpp` (built into target `QORTestPipelines`, which is configured),
  includes `src/components/data/formats/ttf/reader.h` and exercises `qor::res::ttf::Reader` - a
  different class in `src/components` - and its fixture path is a machine-local drive path naming
  `cmakebuild/test/data`, so it cannot run from a checkout that is not on that drive.
- The header that forbids QOR includes is no longer included here. `src/framework/app/role/getfeature.h`
  opens "The QOR itself can never include this header as it requires the defintion of any derived
  application class in use to already be present"; the two files that did include it here now include
  `src/framework/app/application/builder.h` and inline the body of that header's `GetFeature` template -
  `AppBuilder().TheApplication(qor_shared)->GetRole(qor_shared)->GetFeature<thread::ThreadPool>()` -
  once in `ResourceManager`'s constructor and once in `Path::Claim()` (`manager.cpp`,
  `types/pathresource.cpp`). The constructor assignment is load-bearing: `Start()` gates on
  `m_threadPool.IsNotNull()` and logs `serious("ResourceManager requires the ThreadPool Feature.")`
  otherwise. `Path::Claim()` carries no such gate: it posts the scan task through whatever the chain
  returns. The build-order crossing the header used to sit on is still in the tree:
  `docs/agent/repo_map.md` puts `qor_resources` at layer 9 and `qor_application` at layer 10 while this
  link line names `qor_application`, and `builder.h` is that target's header.
- `src/framework/data/resources/types/font/reader.cpp` is named by no `CMakeLists.txt` in the tree, so
  it is compiled by no target - harmless today, since the file is ten lines whose entire body is an
  empty `namespace qor{ namespace framework{ namespace res {` pair, but it means the header it includes
  is checked by nothing.

## See also

[[qor_role]] [[qor_pipeline]] [[qor_error]] [[qor_log]] [[qor_module]] [[qor_uri]]
