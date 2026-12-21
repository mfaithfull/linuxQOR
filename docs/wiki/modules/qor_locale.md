---
Type: WikiPage
PageType: module
Title: "qor_locale"
Target: qor_locale
Status: current
LastVerified: 2026-12-21
Claims: 7
Summary: "The thread-locale flyer: qor::Locale wraps a std::locale and registers it on the current thread's flyer map by construction, restored by destruction."
Anchors:
  - { kind: in-tree, path: src/qor/flyers/locale/CMakeLists.txt, symbol: qor_locale, verified: 2026-12-18 }
  - { kind: in-tree, path: src/qor/flyers/locale/CMakeLists.txt, anchor: commit:6345521003322db4c3bf88941e5558ad9006a018, verified: 2026-12-18 }
  - { kind: in-tree, path: src/qor/flyers/locale/locale.h, symbol: Locale, verified: 2026-12-21 }
Sources:
  - hook-6345521003-qor_locale
Judges:
  - cmake --build cmakebuild --target qor_locale --parallel 8
---

# qor_locale

The thread-locale flyer: `qor::Locale` wraps a `std::locale` and registers itself on the current
thread's flyer map under `LocaleGUID`, so functions needing the locale can look it up
(`src/qor/flyers/locale/purpose.md`).

- The library is SHARED and compiles two TUs - the module registration `qor_locale.cpp` and the
  wrapper `locale.cpp` - stamping `QOR_LOCALE` and the `qor_pp_ver_*` macros PRIVATE and linking
  `qor_module qor_host qor_current qor_interception` (`src/qor/flyers/locale/CMakeLists.txt`).
- `Locale` derives from `Flyer<Locale, BaseLocale>`, the scope-bound flyer handle: construction
  pushes it onto the thread's flyer map and destruction pops it, restoring whatever was underneath
  (`src/qor/flyers/interception/flyer.h`).
- Its surface is the part of `std::locale` a non-copyable flyer handle can carry: constructors from
  nothing, from a C string name and from a `std::string` name, `name()`, equality and inequality,
  and an implicit conversion to `const std::locale&` (`src/qor/flyers/locale/locale.h`).
- Lookup is `new_ref<Locale>()`, which reads the flyer map and hands back the instance already
  registered on this thread, or a null `FlyerRef` when none is installed - so the locale is per
  thread by construction (`src/qor/flyers/interception/flyer.h`).
- `qor_locale.cpp` supplies `ThisModule()`, the one module object the library registers with its
  version string (`src/qor/flyers/locale/qor_locale.cpp`).

## Failure modes

- `Flyer` deletes its copy and move operations, so `Locale` is a scope-bound handle, not a value:
  the value-returning `std::locale` statics (`classic()`, `global()`, `combine()`) are absent and
  callers reach them through `std::locale` directly (`src/qor/flyers/interception/flyer.h`).
- Nothing installs a locale automatically: a thread that has not placed one has no current locale,
  and lookup reports that as null (`src/qor/flyers/locale/status.md`).

## See also

[[qor_module]] [[qor_host]] [[qor_current]] [[qor_interception]]