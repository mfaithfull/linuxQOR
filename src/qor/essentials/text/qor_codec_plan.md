# qor_codec extraction plan — Section 7 Item 1 (D-3 / Q-3)

Source of truth: `docs/qor_text_opportunities.md` §7 item 1, §1 (dependency facts, target
topology), §4/C4, §8 (D-3, Q-3). Written 21 Dec 2026.

Goal: extract a `qor_codec` module from `qor_text`'s `codepage/` folder — codecs + codepage
registry + `Mib` (Q-3) — repoint every user at it, migrate and extend the tests, and validate.
This unblocks the codec duplication (`Shaping_StepE_design.md` §11) and the codepage volume
work (A9/B5) without bloating `qor_text` sources (D-3).

---

## 0. Decisions fixed before any code moves

| # | Decision | Rationale |
|---|---|---|
| P-1 | Module lives at `src/qor/essentials/text/codec/`, target `qor_codec`, added via `add_subdirectory(codec)` from `src/qor/essentials/text/CMakeLists.txt` | Matches the established nested-module precedent: `shaping/` and `unicode/` are siblings under `essentials/text` with their own targets (`text/CMakeLists.txt:3-4`). Acyclic: `qor_codec` links nothing that links back into it. |
| P-2 | Folder renamed `codepage/` → `codec/`; include guards and `// doc:` paths mirror the new path | Guard convention derives from the source-root-relative path (`memory-bank/codingConventions.md` "Files and headers"). Uniform prefix swap `QOR_PP_H_TEXT_CODEPAGE_` → `QOR_PP_H_TEXT_CODEC_` across the moved headers. |
| P-3 | The nine code page instances and nine `CodePageRegEntry` statics move out of `qor_text.cpp:17-35` into the new `qor_codec.cpp` | Registration is a side effect of `ThisModule()` (`docs/src/qor/essentials/text/qor_text.md:8-14`). The registry now belongs to `qor_codec`, so the pages must register there. `qor_text.cpp` keeps only its `Module` (becomes shaped like `qor_unicode.cpp`). |
| P-4 | Shaping's `codec/utf` (`TS_DecodeUtf8/16`, `TS_EncodeUtf8`) is **not** converged in this item | See §9. The extraction enables the convergence (D-3); doing it here would entangle the `definitions.h` split (C6, owned by carve item 3) and risk the 34 goldens. Recorded as the first deferred follow-up. |
| P-5 | No behaviour changes. Same classes, same values, same registration keys (Mib paired with storage unit). | This is a pure relocation + re-export. Any behaviour delta is a bug, not a feature. |

---

## 1. Baseline (before touching anything)

- [ ] Regenerate: `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug` (only `cmakebuild` is a
  CMake tree — `memory-bank/techContext.md` D78; regenerate after every CMakeLists change).
- [ ] Build `QORTest` (one target per command) and run it from its own build directory,
  capturing stdout and stderr. Record the green count `[OK](n/n)` and exit 0. This is the
  regression bar for every later step (shaping goldens and string codec tests are inside
  `QORTest`, so one run covers them).
- [ ] Grep the tree for the old include path to build the full repoint list (do not trust the
  list below alone):
  `rg -n "essentials/text/codepage" src test examples`

## 2. Create the module skeleton

- [ ] `src/qor/essentials/text/codec/CMakeLists.txt`, modelled on `unicode/CMakeLists.txt`:
  - `set(target qor_codec)`; `add_library(${target} SHARED ...)` with the moved TUs (list in §3).
  - `include` `updatebuildnumber.cmake` and `flags.cmake`.
  - `target_compile_definitions(${target} PRIVATE QOR_CODEC qor_pp_ver_major=... ...)` — the
    `QOR_CODEC` token is what flips `qor_pp_module_interface` from import to export
    (`memory-bank/codingConventions.md` "How `qor_pp_module_interface( _X )` resolves").
  - `target_link_libraries(${target} qor_module qor_host qor_reporting)` — start here; adjust
    only if the linker demands more. `TypedAny`/`AnyObject` are header-only (root
    `include_directories`), no link needed.
- [ ] `src/qor/essentials/text/codec/qor_codec.cpp` — module TU modelled on `qor_unicode.cpp`
  (license header, `// doc:` line, `configuration.h` first, `buildnumber.h` under NDEBUG,
  `qor::Module& ThisModule(void)` named e.g. "Querysoft Open Runtime: Codec Module"), plus the
  nine page statics and nine `CodePageRegEntry` statics moved verbatim from `qor_text.cpp:17-35`.
- [ ] `src/qor/essentials/text/codec/purpose.md` — rule of 7: every new folder needs one.
  State: codecs + codepage registry + `Mib`; consumed by `qor_text`, later `qor_textshaping`
  and `qor_textsegment`; ~9 of ~120 `Mib` pages implemented; MBCS/DBCS not yet present.
- [ ] `docs/src/qor/essentials/text/codec/qor_codec.md` — contract doc for `qor_codec.cpp`
  (registration side effect, storage-unit pairing, build-number NDEBUG pattern).

## 3. Move the code (`git mv` to keep history)

From `src/qor/essentials/text/codepage/` to `src/qor/essentials/text/codec/`:

- [ ] Headers: `codepage.h`, `codepagebase.h` (`Mib`, `AbstractCharacterCodec`,
  `CodePageBase`), `codepoint.h`, `codepageregistry.h`, `codepageregentry.h`, `codepages.h`.
- [ ] TUs: `codepageregistry.cpp`, `codepages.cpp` (umbrella TU).
- [ ] `codepages/` subfolder unchanged in shape: `c`, `ascii`, `utf16`, `utf32`, `isolatin1`,
  `isolatin2`, `iso8859-3`, `iso8859-4`, `utf8` (each `.h`/`.cpp`) and `utf8table.h` (shared
  lead-byte length table, header-only).
- [ ] Internal relative includes (`"codepage.h"`, `"codepages/c.h"`, …) keep working because the
  relative layout is preserved; only source-root-relative includes in *consumers* change (§6-7).
- [ ] Update `src/qor/essentials/text/CMakeLists.txt`:
  - `add_subdirectory(codec)` before the `qor_text` target (next to `shaping`/`unicode`, `:3-4`).
  - Remove the eleven `codepage/*` sources from `qor_text`'s source list (`:10-20`).
  - Add `qor_codec` to `qor_text`'s link list (`:32`).

## 4. Export markers and guards (mechanical, must be exhaustive)

- [ ] Flip every `QOR_TEXT` token to `QOR_CODEC` in the moved headers — 50 markers:
  - `codepageregistry.h:20` (`TheCodePageRegistry()`).
  - Per page header, class-level `qor_pp_module_interface_gcc(QOR_TEXT)` + member-level
    `qor_pp_module_interface(QOR_TEXT)`: `c.h`, `ascii.h`, `utf16.h`, `utf32.h`, `utf8.h`,
    `isolatin1.h`, `isolatin2.h`, `iso8859-3.h`, `iso8859-4.h`. Keep the existing two-tier
    pattern (class `_gcc` + per-member) — on MSVC the per-member markers carry the export
    (`memory-bank/systemPatterns.md` HTTP-handler seam note).
  - `utf8.h` and `utf16.h` additionally export `ToUtf8`/`FromUtf8` and `ToUtf16`/`FromUtf16`.
- [ ] Rename include guards `QOR_PP_H_TEXT_CODEPAGE_*` → `QOR_PP_H_TEXT_CODEC_*` in every moved
  header, including the closing `#endif//...` comments (no space, per convention).
- [ ] Update every `// doc:` line in the moved files to the mirrored `docs/.../codec/` path, and
  move the docs themselves: `docs/src/qor/essentials/text/codepage/**` →
  `docs/src/qor/essentials/text/codec/**` (16 files, `git mv`).

## 5. Migrate `qor_text.cpp`

- [ ] Remove the codepage includes and the eighteen statics (`qor_text.cpp:10-11,17-35`); keep
  `ThisModule()` returning the `Module`.
- [ ] Update `docs/src/qor/essentials/text/qor_text.md`: the registration contract moves to
  `qor_codec`; state that codec resolution now depends on `qor_codec`'s `ThisModule()` having
  run (the empty-registry `std::logic_error` caveat survives, just under a different module).

## 6. Repoint `qor_text` internals (include paths only; no code changes)

- [ ] `abstractstring.h:14,16` — `codepages.h`, `codepageregistry.h` (`GetCodec()` at `:921`
  calls `TheCodePageRegistry()`; the exported symbol now lives in `qor_codec`, which `qor_text`
  links per §3).
- [ ] `strings/strings.h:8`, `strings/utf8string.h:13`, `strings/utf16string.h:13`,
  `strings/localstring.h:17`, `numeric.h:11`, `iterators/utf8iterator.h:9` (`utf8table.h`),
  `buffers/encodedbuffer.h:9`.
- [ ] `qor_text.cpp` per §5.

## 7. Repoint external consumers (the scope beyond `qor_text` — easy to miss)

Include repoint + link-list addition (`qor_codec`) for every target that references codec
symbols:

- [ ] `qor_jsondata` — `parser/nodes/character.h:11`, `parser/states/_2/character.h`,
  `parser/states/_4/string.h` (instantiate `UTF8CodePage`). Add `qor_codec` to
  `src/components/data/formats/json/CMakeLists.txt`.
- [ ] `qor_css` — `cssparse.cpp:22`, `generator/states/_text.cpp:13` (`ToUtf8`/`FromUtf8`,
  static `UTF8CodePage`). Add `qor_codec` to `src/components/data/formats/css/CMakeLists.txt`
  (already links `qor_text` at `:35`).
- [ ] `qor_html` — `model/domparser.cpp:11` (`qor::ToUtf8`). Add `qor_codec` to
  `src/components/data/formats/html/CMakeLists.txt` (links `qor_text` at `:45`).
- [ ] `qor_unicodetextfilter` — `textfilter.cpp:9` uses the `codepoint_decoded_length` table
  (header-only; include repoint only, no new symbol). Add `qor_codec` anyway if any codec
  function is referenced; the linker decides.
- [ ] `winqor_console` — `ui/wincon/consolehelper.h:10` includes `codepages.h` but greps show no
  symbol use (only `unsigned int` console codepage IDs and TODO comments). Verify; remove the
  include if truly unused, otherwise repoint + link.
- [ ] Audit-only, no expected change: `qor_error` and `qor_ttf` link `qor_text` but grep shows
  no direct codec symbol use. If a build produces LNK2019 for a codec symbol, add `qor_codec`
  to that target rather than re-exporting from `qor_text`.
- [ ] Re-run the §1 grep; zero hits for the old path outside the moved files and docs.

## 8. Migrate and extend the tests

Migration (mirror `src/`; convention `memory-bank/codingConventions.md` "Tests"):

- [ ] `git mv` the four codec test files to `test/text/codec/`:
  `test_codepageregistry.cpp`, `test_codecvalues.cpp`, `test_utf8codepage.cpp`,
  `test_utf16codepage.cpp`. Repoint their includes to the new path.
- [ ] Update `test/CMakeLists.txt:80-83` to the new paths, and add `qor_codec` to **both**
  `QORTest` link lists (Linux `:100-107`, Windows `:111-118`). String tests (`test_utf8string`,
  `test_localstring`, `test_codestring`, …) stay in `test/text/` — they exercise codecs through
  `AbstractString`, so they need the link but not the move.

Missing tests to add (the current suite only covers registry lookups, encode-space guards, and
the zero-available/sign-extension regressions):

- [ ] `test/text/codec/test_utf8codec.cpp` — 4-byte round-trip (e.g. U+1F600); overlong,
  truncated, surrogate-half and invalid-continuation inputs each decode to U+FFFD;
  `ToUtf8`/`FromUtf8` round-trip including empty input. (`ToUtf8`/`FromUtf8` are exported and
  currently untested anywhere in the tree.)
- [ ] `test/text/codec/test_utf16codec.cpp` — surrogate-pair encode/decode round-trip;
  unpaired-surrogate decode behaviour; `ToUtf16`/`FromUtf16` round-trip.
- [ ] `test/text/codec/test_iso_roundtrip.cpp` — latin1/2/3/4 mapped-codepoint encode/decode
  round-trips; high-byte pass-through; C/ASCII round-trip across the full byte range.
- [ ] `test/text/codec/test_codepoint.cpp` — `CodePoint` comparison operators (`==`, `!=`,
  `<`, `<=`, `>`, `>=`), currently untested.
- [ ] `test/text/codec/test_charsetof.cpp` — `charset_of<Mib::X>::type` resolves to the right
  `CodePage<C, M>` for every implemented page.
- [ ] Extend `test_codepageregistry.cpp` — re-registering a Mib (overwrite), unregistering an
  unknown Mib (no-op), `Register` with empty name/alias/MIME (index-skip branches).
- [ ] Optional (qor_text side): a `LocalString` with an unregistered Mib that asserts
  `GetCodec()` throws `std::logic_error` (the documented empty-registry path).
- [ ] Every assertion chains a proposition (`qor_pp_assert_that(expr).isTrue();` style); assert
  on observable API state, not internals.

## 9. Deferred follow-ups (recorded, not done here)

- **Shaping codec convergence** — `shaping/codec/utf.{h,cpp}` (`TS_DecodeUtf8/16`,
  `TS_EncodeUtf8`) duplicates the qor_text UTF codecs (`Shaping_StepE_design.md` §11). D-3
  exists to resolve this, but convergence is deferred past this item because: (a) it touches
  `TS_decode`/`TS_encode_utf8`/`TS_decode_utf16_flags` in `definitions.h`, which C6 assigns to
  `qor_codec` as part of the carve's header split (item 3); (b) ~10 call-site TUs across
  `segment/`, `engine/`, `font/`, `interface/` would change; (c) KBTS decode semantics vs
  `UTF8CodePage`'s U+FFFD substitution are not proven equivalent — the 34-case golden oracle
  must gate any switch. When it lands: move `codec/utf` into `qor_codec`, link
  `qor_textshaping` → `qor_codec`, delete `shaping/codec/`, re-run goldens.
- **A9 / B5** — the ~110 missing `Mib` pages and MBCS/DBCS logic now have a home; scheduled
  independently.
- **A10** — target-side transcode validation builds on this module's codecs.

## 10. Validation (all steps green before the item is done)

- [ ] Regenerate `cmakebuild` (CMakeLists changed in §2, §3, §7, §8).
- [ ] Build one target per command: `qor_codec`, `qor_text`, `qor_textshaping`, `qor_jsondata`,
  `qor_css`, `qor_html`, `qor_unicodetextfilter`, `winqor_console`, `QORTest`. No LNK2019
  (stale-tree or missing-link symptom, `memory-bank/techContext.md`).
- [ ] Run `QORTest` from its own build directory, capture stdout + stderr: expect the baseline
  `[OK](n/n)` count **plus the new cases**, exit 0. The 34 shaping goldens and all string tests
  must be unchanged-green — P-5 means zero behaviour delta.
- [ ] Grep the build log for `FAIL`; grep the tree for leftover `QOR_TEXT` markers in moved
  files and leftover `essentials/text/codepage` includes.
- [ ] Hygiene sweep: `text/status.md:4-5` (codepage line now describes `qor_codec`),
  `docs/wiki/index.md` (add `qor_codec` entry), `docs/wiki/modules/qor_text.md:34-37` (codepage
  paths), `src/qor/dependency.md` (add `qor_codec` line; refresh the stale `qor_text` line).
- [ ] Update the memory bank (`memory-bank/now.md` plan checkboxes; `systemPatterns.md` if the
  module-add checklist needs a correction).

## Risks

1. **Registration order** — codec resolution requires `qor_codec`'s `ThisModule()` to have run
   (`qor_text.md` contract). Consumers link `qor_text` → `qor_codec`, so the module loads; the
   migrated registry tests and string tests prove it. If an empty-registry throw appears,
   investigate module init order before working around it.
2. **MSVC export rule** — keep the two-tier marker pattern; the `_gcc` class variant expands to
   nothing on MSVC, per-member markers carry the export (`systemPatterns.md`).
3. **Cycle safety** — `qor_codec` links only `qor_module qor_host qor_reporting`; nothing links
   back into it from `qor_text`, so CMake generate cannot reject it (cf. the `qor_unicode`
   cycle note, `systemPatterns.md` item 8).
4. **Exhaustiveness** — the repoint lists above are grep-verified snapshots, not proof. The §1
   and §7 greps are the gate; a missed consumer shows up as a compile or link error, never
   silently.