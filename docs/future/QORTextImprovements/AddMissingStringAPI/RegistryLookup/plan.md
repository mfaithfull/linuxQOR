---
Type: Plan
Title: "Registry lookup"
Parent: "../plan.md"
Level: 2
Cursor: 5
Items:
  - Title: Add registry lookup by name, alias and MIME
    Status: Atomic
    Content:
  - Title: Make custom code-page registration safe
    Status: Atomic
    Content:
  - Title: Update the codepageregistry doc mirror
    Status: Atomic
    Content:
  - Title: Add registry tests in a new test_codepageregistry.cpp
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

Give the code-page registry the lookup and registration surface review Section C reports missing: lookup by name/alias/MIME (the aliases are stored but never searched) and a safe way to register a custom code page.

## Context

Inherited from AddMissingStringAPI (Level 1), which inherits the root plan (15 Dec 2026):

- Root goal: fix the qor_text review defects in the section E priority order, then add the missing string API surface (section C). This is the last item, so it assumes the sibling fixes have landed.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only). The code-page tests are already wired (test/CMakeLists.txt:80-81: test_utf16codepage, test_utf8codepage); this plan adds a NEW test file, so it changes test/CMakeLists.txt and reconfigures per D78.
- Sibling capability groups: Comparison; Mutation; Search and inspection; Case and Unicode; Numeric conversion; Interop and conversion.

Evidence (docs/text_review.md section C, re-read 15 Dec 2026; code re-read 16 Dec 2026):

- "Registry: no lookup by name/alias/MIME (aliases are stored but unused); no way to register a custom code page safely."
- `CodePage` stores `m_name`, `m_MIMEName` and `m_aliases` (codepage.h:38-40) but they are **protected** with no public accessors, and `CodePageRegistry` is keyed only by `Mib` (codepageregistry.h:50, `std::map<Mib, AnyObject>`); `GetCodePage(Mib)` (codepageregistry.h:42-46) is the only lookup, returning `AnyObject::EmptyObject()` on a miss.
- The registry is type-erased: `CodePageRegEntry<C, M>` wraps the caller's pointer in `TypedAny<AbstractCharacterCodec<C>>` (codepageregentry.h:18-21) and `Register(Mib, AnyObject)` stores it. The concrete `CodePage<C, M>` type is not recoverable from the `AnyObject`, so the registry cannot read name/alias/MIME by downcast - the metadata must be passed to `Register` at registration time, which requires public accessors on `CodePage`.
- The code pages do carry the metadata: `UTF8CodePage::UTF8CodePage() : CodePage("UTF-8", "UTF-8", aliases, 1)` (utf8.cpp:37, alias "csUTF8"); ISOLatin1 carries eight aliases (isolatin1.cpp:12). So a name/alias/MIME index is populated from real data.
- The alias loop also underflows `aliasCount` and stores aliases reversed (review B55, codepage.h:24-28) - harmless but sloppy; this item does not fix that, only indexes the aliases as stored.
- Review B52: the registry is a process-global `std::map` with no mutex - "not thread-safe if registration ever races use."

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. This plan ADDS a test file to test/CMakeLists.txt, so the configure step MUST be re-run after the CMakeLists change (D78). `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81). A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals.
- **New test file**: goes under `test/text/`, named `test_codepageregistry.cpp`, added to the `add_executable(QORTest ...)` list at test/CMakeLists.txt:5-81, then reconfigured (D78). Conventions: `memory-bank/codingConventions.md` (## Tests).
- **Global-registry side effect**: the registry is process-global; a custom-registration test registers into it. Unregister the custom page after the test (or rely on process exit) so later cases are not affected.

## Decisions

- **Lookup surface**: add `GetCodePageByName`, `GetCodePageByAlias` and `GetCodePageByMIME` to `CodePageRegistry`, backed by secondary indexes (name/alias/MIME -> Mib) built at `Register` time. Each lookup resolves to a Mib and reuses `GetCodePage(Mib)`, returning the same `AnyObject` the Mib lookup returns, or `AnyObject::EmptyObject()` on a miss (matching GetCodePage's miss behaviour).
- **Metadata access path**: `CodePage` gains public accessors `GetName()`, `GetMIMEName()`, `GetAliases()` (the members are protected, codepage.h:38-40); `CodePageRegEntry<C, M>` reads them from the `CodePage<C, M>*` it already holds and passes name/MIME/aliases to `Register`, which builds the secondary indexes. This is the only workable path - the registry is type-erased and cannot downcast the `AnyObject` to recover the metadata.
- **Alias indexing**: the alias index is built from each code page's `m_aliases` as stored; the reversed-storage/underflow quirk (B55) is indexed as-stored (this item does not change CodePage's alias loop).
- **Safe registration - a mutex (settled 16 Dec 2026)**: a mutex guards `m_codePageMap` and the secondary indexes across `Register`/`Unregister`/`GetCodePage` and the new lookups, addressing B52's race directly. A documented register-before-use constraint was rejected - the mutex is the safer default given B52 and the process-global registry.
- **Placement**: codepageregistry.h (indexes, lookups, mutex, Register metadata), codepage.h (public accessors), codepageregentry.h (pass metadata). The Mib-keyed map and `GetCodePage(Mib)` keep their behaviour.
- **Out of scope**: the registry initialization coupling (code pages register only when ThisModule() runs, qor_text.cpp:13-38 - review B52, a separate concern); the B55 alias-loop underflow; MIME lookup correctness for code pages with an empty MIME name (the item notes any such code pages).

## Add registry lookup by name, alias and MIME

Edit codepage.h, codepageregistry.h and codepageregentry.h, in one coherent change: codepage.h - add public accessors `GetName()`, `GetMIMEName()`, `GetAliases()`; codepageregistry.h - build secondary indexes (name/alias/MIME -> Mib) at `Register` time (Register gains metadata parameters) and add `GetCodePageByName`/`GetCodePageByAlias`/`GetCodePageByMIME`, each resolving to a Mib and reusing `GetCodePage(Mib)`, returning `AnyObject::EmptyObject()` on a miss; codepageregentry.h - `CodePageRegEntry<C, M>` reads the accessors from its `CodePage<C, M>*` and passes the metadata to `Register`. Three units of one kind over three named artifacts - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78) - the lookups compile and the existing Mib lookup is unchanged.

## Make custom code-page registration safe

Edit codepageregistry.h only, in one coherent change: add a mutex member and lock `m_codePageMap` and the secondary indexes across `Register`/`Unregister`/`GetCodePage` and the name/alias/MIME lookups added in the previous item, per the safe-registration Decision. One unit of one kind over one named artifact - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78).

## Update the codepageregistry doc mirror

Edit `docs/src/qor/essentials/text/codepage/codepageregistry.md` to record the new lookup surface (name/alias/MIME), the miss behaviour (`AnyObject::EmptyObject()`), the metadata-access path (CodePage accessors + Register metadata), and the registration-safety shape (mutex). Stop condition: re-read of the mirror reflects the additions.

## Add registry tests in a new test_codepageregistry.cpp

Create `test/text/test_codepageregistry.cpp` and add it to the `add_executable(QORTest ...)` list at test/CMakeLists.txt:5-81, then reconfigure (D78). Cover: lookup by name, by alias, by MIME for a registered code page (e.g. UTF8 - name "UTF-8", alias "csUTF8"); a miss returns `AnyObject::EmptyObject()`; the Mib lookup still works; a custom code page registered round-trips (define a minimal custom code page in the test, register it, look it up, then Unregister so later cases are unaffected). Two units of one kind (one new test file, one CMakeLists edit) - within the leaf budget. Stop condition: `QORTest` builds with the new fixtures listed.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) - reconfigure first, since this plan changed test/CMakeLists.txt - and run the executable (D8: no ctest). Stop condition: exit 0 with the registry fixtures included.

## Resume

`Cursor: 5` - all five items are executed. The decision graduated to `docs/agent/decisions/D176.md`.

- **Add registry lookup by name, alias and MIME**: `CodePage` gained public `GetName()`/`GetMIMEName()`/`GetAliases()` accessors (members stay protected); `CodePageRegistry` gained three secondary `std::map<std::string, Mib>` indexes (name, alias, MIME) built at `Register` time, with `Register` gaining defaulted `name`/`MIMEName`/`aliases` parameters because the registry is type-erased and cannot recover the metadata from the stored `AnyObject`; `GetCodePageByName`/`GetCodePageByAlias`/`GetCodePageByMIME` each resolve to a Mib and reuse the Mib lookup through a private `GetCodePageUnlocked`, returning `AnyObject::EmptyObject()` on any miss. Empty keys are not indexed; index keys are overwritten by later registrations while the Mib map keeps the first page. `CodePageRegEntry` reads the accessors from its page and passes the metadata to `Register`.
- **Make custom code-page registration safe**: one `std::mutex` guards the Mib map and all three indexes across `Register`/`Unregister`/`GetCodePage` and the new lookups, per the settled Decision (B52's race addressed directly; the documented-constraint alternative stays rejected). The destructor clears all four containers.
- **Update the codepageregistry doc mirror**: `docs/src/qor/essentials/text/codepage/codepageregistry.md` records the lookup surface, the miss behaviour, the metadata path, the index semantics and the mutex, replacing the "no declared thread-safety" claim. `codepage.md` (accessors) and `codepageregentry.md` (metadata passed to `Register`, indexes pruned on unregister) were updated in the same change.
- **Add registry tests in a new test_codepageregistry.cpp**: five fixtures - metadata accessors on `UTF8CodePage`; by-name/alias/MIME lookup for UTF-8 and ISOLatin1's `latin1` alias resolving to the same objects as the Mib lookup; misses on all three keys (`IsNull()` plus a null typed codec pointer); the Mib lookup unchanged (UTF16 hit, `Mib::Unicode` miss); and a custom `MinimalTestCodePage` under the unregistered `Mib::ISOLatin5` registered through a scoped `CodePageRegEntry`, found by name, alias (`minimal-test`) and MIME (`text/x-minimal-test`), then unregistered at scope exit so later cases are unaffected. Wired into `QORTest` at test/CMakeLists.txt and reconfigured per D78.
- **Run the QORTest gate**: `[OK](817/817)`, exit 0, build exit 0 after the D78 reconfigure, all five fixtures green individually via `QORTest.exe <name>`. RED not observed (additive API; the fixtures cannot compile without the new members). The pre-change suite was green at `[OK](812/812)`.