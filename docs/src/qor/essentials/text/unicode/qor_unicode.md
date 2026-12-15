# qor_unicode.cpp contract

The module identity translation unit for `qor_unicode`. Every QOR
module provides `ThisModule()`; this file supplies the module object
for the unicode library and nothing else.

## Contract

- `ThisModule()` returns the process-wide module instance for
  `qor_unicode`, named "Querysoft Open Runtime: Unicode Module",
  carrying the build's version string.
- The buildnumber header is included only in release builds
  (`NDEBUG`), matching the tree-wide pattern for version strings.
- The build target defines `QOR_UNICODE` privately and links the
  module, host, reporting and current essentials. The compiled
  translation units of this library carry the module identity and the
  table-backed property lookups; the property classes themselves are
  header-declared and used through the library that builds them.