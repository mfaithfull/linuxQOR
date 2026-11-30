---
Type: WikiPage
PageType: module
Title: "qor_property"
Target: qor_property
Status: current
LastVerified: 2026-11-30
Claims: 7
Summary: "Generic properties and collections, convertible to and from structs by recursive reflection; header-only prototype, experimental, with the JSON bridge now in qor_jsondata."
Sources:
  - refresh-20261130-1
Anchors:
  - { kind: in-tree, path: src/qor/property, symbol: Property, verified: 2026-11-30 }
  - { kind: in-tree, path: src/qor/property/property.h, symbol: Property, verified: 2026-11-30 }
  - { kind: in-tree, path: src/qor/property/propertyvalue.h, symbol: PropertyValue, verified: 2026-11-30 }
Judges:
  - cmake --build cmakebuild --target QORTest --parallel 8
---

# qor_property

Generic properties and collections, convertible to and from structs by reflection, variant-based and
JSON-convertible - a prototype marked Interim and not ready for the 0.5 release
(`src/qor/property/purpose.md:1-4`, `src/qor/property/status.md:1-4`).

- It is header-only: there is no `src/qor/property/CMakeLists.txt`, no `.cpp` and no build target -
  `status.md:5` states "it is header-only and covered by `test/property/test_property.cpp`". The
  folder is four headers - `property.h` (345 lines, `class Property` at `:41`), `propertyvalue.h`
  (174, `class PropertyValue` at `:56`), `propertygenerator.h` (49) and `propertyname.h` (16) - plus
  `purpose.md`, `status.md` and a 206-line `review301126.md`.
- The rewrite that made it header-only deleted `CMakeLists.txt`, `qor_property.cpp`, `propertybase.h`,
  `propertymap.h`, `propertyvector.h`, `propertyvalue.cpp`, `propertyvaluebase.h` and `value.h`
  (commit `9c801ab7`), so the `qor_property` name that still appears in link lines is a dangling
  reference: `test/operational/CMakeLists.txt:22` and `:31` and eight experimental examples
  (`examples/experimental/canvastest/CMakeLists.txt:14` and the egl/microui/opengles/tui/retropad/
  eventer/hydra siblings) name a target that no `add_library` or `set(target ...)` defines anywhere.
- Its only compile in the tree is the test: `test/CMakeLists.txt:65` puts `property/test_property.cpp`
  in the `QORTest` source list, and the `##qor_property` link lines (`test/CMakeLists.txt:93`, `:104`)
  stay commented out - harmless now, because a header-only component needs no link edge.
- The JSON bridge is not here: both directions are implemented in `qor_jsondata` as
  `Value::FromProperty` and `Value::ToProperty` (`src/qor/property/status.md:12-14`,
  `review301126.md` 6), so the dependency runs `qor_property -> qor_jsondata` by include, not by link -
  see [[qor_jsondata]].
- `ToStruct` and `FromStruct` are recursive: a nested struct becomes a nested `Property` and
  round-trips back, binding from a nested `Property`, a `PropertyVector` of fields or a `PropertyMap`
  keyed by field name (`status.md:6-9`, `review301126.md` 1.2 and 5.5).

## Failure modes

- The page's old judge `cmake --build cmakebuild --target qor_property` names no target: the rewrite
  deleted the `CMakeLists.txt` that declared it, so that command cannot configure. The only thing that
  compiles these headers is `QORTest` via `test_property.cpp` - a green `QORTest` is the whole
  falsification this header-only page can carry.
- The dangling `qor_property` link references are a field nothing checks: no target defines the name,
  so the example and `test/operational` link lines resolve to nothing, and only a CMake configure of
  one of those targets would surface it - nothing in the wiki or the build graph records it.

## See also

[[qor_jsondata]] [[qor_module]] [[qor_host]] [[qor_reporting]] [[qor_current]]
