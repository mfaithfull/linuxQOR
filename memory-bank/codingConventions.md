# QOR Coding Conventions

Authoritative source: `docs/skills/QORconventions.md`. This file is a quick reference. Where the codebase is inconsistent, the authoritative document wins.

## Placement

See `memory-bank/systemPatterns.md` for the layering rules. In short: `src/configuration` first include, `src/macros` preprocessor library, `src/platform` OS/compiler/arch specifics, `src/qor` universal facilities, `src/framework` structural application elements, `src/components` optional modules. Every new folder gets `purpose.md`; volatile state gets `status.md`.

## Files and headers

- License header first in every file:
  ```cpp
  // Copyright Querysoft Limited 2008 - Present
  // SPDX-License-Identifier: BSL-1.0
  ```
  Older files may carry full BSL-1.0 text; third-party-derived code keeps original attribution after the QOR header.
- Include guards: `QOR_PP_H_` plus the source-root-relative path under `src/`, upper-cased with `_` separators. Closing `#endif` comment has no space, e.g. `#endif//QOR_PP_H_MEMORY`.
- Include order: `"src/configuration/configuration.h"` first in every `.cpp`, and before other QOR headers in `.h` files using `qor_pp_*`; then standard library headers; then other QOR headers by source-root-relative path; then local headers.
- Formatting: 4-space indent unless the file being edited uses tabs; control-flow braces on same line; function definitions put signature on one line and `{` on next; small accessors can be inline in headers; namespace closing comment names the full namespace.

## Naming

| Item | Convention | Examples |
|---|---|---|
| Namespaces | lower case, mirror folder path | `qor`, `qor::io::filesystem`, `qor::components::protocols::http` |
| Classes/structs | PascalCase | `UTF8String`, `MockRepository`, `SingletonInstanceHolder` |
| Interfaces | `I` prefix; implementations drop it | `IRole`/`Role`, `IFileSystem`/`FileSystem` |
| Methods | PascalCase, verb-first | `GetName()`, `SetRole()`, `AddSubsystem()` |
| Boolean queries | `Is*` / `Has*` | `IsEmpty()`, `HasWhen()` |
| Members | `m_` + PascalCase/camelCase | `m_Name`, `m_buffer` |
| File-static globals | `_` prefix, often anonymous namespace | `static qor::Library _qor_library(...)` |
| Global accessors | `The*` / `This*` | `ThePlatform()`, `ThisModule()` |


## Comments
 - When writing a comment into a source file you never extend an existing comment. Old comments must be removed to prevent distraction by stale information. More than 2 lines is not a comment it belongs in documentation. Source code is not a log of work.
 - Anything longer than a comment belongs in the shadow doc tree: `docs/src/<path>/<name>.md` for `src/<path>/<name>.<ext>`. The association is a link comment placed after the license header and before the include guard:
   ```cpp
   // doc: docs/src/qor/flyers/error/errorbase.md
   ```
   The path is derived mechanically from the source path; add the link whenever you edit a file that lacks it, and never rewrite one you are not editing. A missing doc means no contract is recorded, not that none applies.
 - Before editing a source file, read its doc if one exists. When an edit changes the contract the doc records, update the doc in the same change; a doc that contradicts the code is worse than no doc.

## Module interface

- Export APIs with `qor_pp_module_interface` or `qor_pp_module_interface_gcc(QOR_X)` where GCC/Clang-specific export handling is needed.
- Interface-only headers are implemented by components using import/export pairing.
- Consumers force a specific implementation with `qor_pp_module_requires(IName)`.
- A QOR lib target normally uses a `QOR_<MODULE>` PRIVATE compile definition and a file-static `Library` singleton.

### How `qor_pp_module_interface( _X )` resolves

`_X` is the module token `QOR_<NAME>` (uppercase, matching the owning target's compile definition). It is not a decorator - it selects the linkage marker:

```cpp
// src/configuration/configuration.h:33-34
#define qor_pp_module_interface( _X ) qor_pp_if(qor_pp_is_empty(_X), qor_pp_import, qor_pp_export)
#define qor_pp_module_external( _X )  qor_pp_if(qor_pp_is_empty(_X), qor_pp_export, qor_pp_import) // inverted/client view
```

- `_X` empty/undefined -> `qor_pp_import`. `_X` defined (non-empty) -> `qor_pp_export`. So one header reads as an **export** in the library that owns the module and as an **import** everywhere else.
- `_X` is defined in the **exporting library's** `CMakeLists.txt`: `target_compile_definitions(${target} PRIVATE QOR_<NAME> qor_pp_ver_major=... ...)` (155 module targets do this; e.g. `src/components/data/pipeline/filters/linereader/CMakeLists.txt:8`). Consumers (tests, examples, other modules) never define it and never inherit it - no module publishes `QOR_<NAME>` as `INTERFACE`/`PUBLIC`.
- The marker spelling is toolchain-specific: MSVC `__declspec(dllexport)` / `__declspec(dllimport)` (`src/platform/compiler/msvc/msvc.h:40-41`); GCC/Clang `__attribute__((__visibility__("default")))` / nothing (`gcc/gcc.h:21-22`, `clang/clang.h:31-32`). `cmake/flags.cmake` compiles GCC/Clang with `-fvisibility=hidden`, so there the export marker is what makes a symbol visible across the `.so` boundary at all.
- `qor_pp_module_interface_gcc( _X )` (`configuration.h:39-45`) is the class-level variant: forwards to `qor_pp_module_interface(_X)` on GCC/Clang, expands to **nothing** on MSVC - on MSVC the per-member markers carry the export.

## Memory management

- QOR-style code does not use raw `new`/`delete`, `unique_ptr`, or `shared_ptr`.
- Create objects with `new_ref<T>(args...)`; arrays use `new_array_ref(count, args...)`.
- Construction stages: `instancer_of<T>::type::Instance` -> `factory_of<T>::type::Construct` -> `source_of<T>::type` -> `allocator_of<T>::type`.
- ref_of<T>::type resolves to the type that will be returned by new_ref<T>
- Store references as members using declared ref traits such as `qor_pp_declare_ref_of`.

## Tests

- Add tests in the area mirroring `src/`; file names `test_<thing>.cpp`; camelCase test case names.
- Register new test files in the owning test CMakeLists. Do not use ctest: no `enable_testing()` or `add_test()`.
- Green test run = executable output `[OK](n/n)` plus exit 0, run from its own build directory.
- Every assertion must chain a proposition: `qor_pp_assert_that(expr).isTrue();`.
- Assert on observable API state, not internals or log output.
- Test-first discipline: research first, write one test first, see RED, then implement the smallest piece that makes it GREEN. Report honestly when RED was not observed.

## Working preferences

- Follow `docs/skills/QORconventions.md` exactly.
- Prefer `new_ref<T>()` over raw ownership primitives.
- Prefer standard-library facilities such as `std::to_chars` when they meet format requirements.
- Match local file style when editing legacy code.
