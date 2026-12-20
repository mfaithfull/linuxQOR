# Implementation plan for qor_textshaping

Port Jimmy Lefevre's `kb_text_shape.h` (zlib, v2.34a, 34,377 lines) into a
QOR-conventions-compliant `qor_textshaping` module without breaking behaviour.
The original is the source of truth; the port is a guarded transformation of a
copy, never a rewrite.

## Decisions (18 Dec 2026)

- **D1** `shaping/archive/` is the remains of a previous HarfBuzz-based attempt.
  Remove it, together with its orphaned docs: every file under
  `docs/src/qor/essentials/text/shaping/` except `qor_textshaping.md`, plus
  `docs/src/qor/essentials/text/shaping/layout/direction.md`.
- **D2** The consumer is eventually the UI layer; the relationship to
  `qor_unicode` is still to be determined. Step F's API shape depends on both.
- **D3** The zlib notice is reproduced in each extracted file, after the standard
  QOR header, as attribution. Fixture fonts may be added under `test/data`.
- **D4** The first pass keeps KBTS allocation (`KBTS_MALLOC`/`KBTS_FREE`, arena)
  and `kbts_shape_error` untouched. Mark every non-QOR allocation site and keep a
  consolidated list in `shaping/status.md`; return to the QOR-allocation and
  error-system decisions once the complexity is visible.
- **D5** Step 2 is deferred. Its scope is built from the limitations documented in
  `kb_text_shape.h` Ln 1543-1575 (LANGUAGE SUPPORT, FONT SUPPORT, OTHER LIMITATIONS).
- **D6** Font loading stays stdio-based initially. It is replaced by `qor::pipeline`
  and `src/components/data/formats/ttf` only after the code is fully decomposed into
  single-class or similar-sized TUs.
- **D7** `kb_text_shape.h` is kept unmodified and buildable as the source of truth.
  Drift introduced in the transformed copy is caught by differential testing against
  the original's output.

## Oracle and reference strategy (D7 mechanics)

- The reference TU is `kb_text_shape.c`: `#define KB_TEXT_SHAPE_IMPLEMENTATION` plus
  `#include "kb_text_shape.h"`. It is built as a dedicated target that is **never
  linked into the shipped `qor_textshaping`**, because the copy keeps the same
  `extern "C" kbts_*` symbol names until Step D moves it into `qor::textshaping`.
- Primary drift oracle: **golden outputs**. A reference tool runs the untouched
  original over a fixed corpus (fixture fonts + representative text runs) and dumps
  glyph sequences, clusters and positions to committed files under `test/data`.
  Transformed-code tests (Step G) compare live output against the goldens.
- Goldens work at every transformation stage. After Step D, when the copy lives in
  `qor::textshaping` and no longer collides with the reference symbols, a live
  in-process differential test can be added for extra confidence.
- The corpus started Latin-only (the five `sample-font-*.ttf` in `test/data`),
  exercising GSUB/GPOS/kern/ligature paths. The D3 script fonts have since landed
  (20 Dec 2026): seven OFL Noto fonts (Arabic, Devanagari, Bengali, Thai, Myanmar,
  Khmer, Hebrew) plus mixed-script runs — 34 cases enumerated in
  `test/data/goldens/corpus.tsv`, driven by `tools/goldensweep`.

## 0. Prerequisites

- [x] Remove `shaping/archive/` and the orphaned shaping docs (D1).
- [x] Wire `add_subdirectory(shaping)` into `src/qor/essentials/text/CMakeLists.txt`.
- [x] Make `kb_text_shape.c` the reference TU and build it as a dedicated target
      (static lib or test-only), not linked into `qor_textshaping`.
- [x] Add the reference/golden tooling target that produces the baseline outputs.
- [x] Regenerate `cmakebuild`; confirm a green baseline before any transformation.

## 1. Port kb_text_shape.h to QOR conventions without breaking it

### A. copy the original header kb_text_shape.h to qor_textshaping.h and make sure it compiles

The copy starts byte-identical. Add an implementation TU for the copy (the
declare-anywhere `KB_TEXT_SHAPE_IMPLEMENTATION` define) so the module builds the
implementation, not just declarations. Both the reference TU and the copy TU must
compile; the copy TU's `kbts_*` symbols stay inside `qor_textshaping` and never
share a binary with the reference target until Step D.

### B. Replace as many of the KBTS_* macros with existing qor_pp_* equivalents as possible

`KBTS_EXPORT` goes away entirely in the C++ context; the module boundary is exported
with `qor_pp_module_interface(QOR_TEXTSHAPING)` in Step F. No compiler, hardware or
platform-specific definitions or conditions remain in `qor_textshaping.h`; each
belongs in `qor_compiler`, `qor_arch` or `platform/os/xxx` headers. Mapping:

| KBTS construct | Replacement |
|---|---|
| `kbts_u8..u64`, `kbts_s8..s64` | `<stdint.h>` `uintN_t` / `intN_t` |
| `kbts_un`, `kbts_sn`, `kbts_uptr` | `size_t` / `ptrdiff_t` (amd64-only, D17, collapses `KB_TEXT_SHAPE_POINTER_SIZE`) |
| `kbts_b32` | `bool` |
| `KBTS_INLINE` | `qor_pp_forceinline` (or plain `inline`) |
| `KBTS_NOINLINE` | `qor_pp_noinline` |
| `KBTS_EXPORT` | removed internally; boundary export at Step F |
| `KBTS__FALLTHROUGH` | `[[fallthrough]]` |
| `KBTS_ALIGNOF` | `alignas` / `std::alignment_of` |
| `KBTS_MEMSET` / `KBTS_MEMCPY` / `KBTS_MEMMOVE` | `<cstring>` `std::memset` etc |
| `KBTS_MALLOC` / `KBTS_FREE` | kept in first pass (D4), marked |
| `<intrin.h>`, `<xmmintrin.h>`, `<smmintrin.h>` | move to `qor_arch` or remove |
| `KB_TEXT_SHAPE_IMPLEMENTATION`, `KB_TEXT_SHAPE_STATIC`, `KB_TEXT_SHAPE_NO_CRT` | removed (no longer declare-anywhere) |

### C. break files out of qor_textshaping.h

Extract a block of lines representing a single type or a single function into a new
file with the QOR license, the reproduced zlib attribution after it (D3), and its own
include guard. Then `#include` the new file at the extraction point in
`qor_textshaping.h`. In the limit this leaves `qor_textshaping` as a pure aggregate
header that includes the set of new headers and encodes the dependency order
directly. After each stage `qor_textshaping.h` must still compile. Group extractions
by subsystem (rule of 7) rather than one flat directory; give each group a
`purpose.md`. Every extracted file carries a `// doc:` link after its license header
pointing at a mirrored doc under `docs/src/qor/essentials/text/shaping/`.

### D. Every extracted header gets a .cpp file

The copy is decomposed into one TU per extracted header. `engine/pipeline.h` with
`engine/pipeline.cpp` is the canonical example, and the same shape is applied to the
remaining 58 subsystem headers (core 5, codec 1, ucd 1, segment 4, font 15, engine 32).
`definitions.h` and `api.h` carry no bodies and need no `.cpp`.

**The TU pattern.** For each extracted header `X.h`:

- `X.cpp` sits beside it under the same basename. It carries the QOR license, the
  reproduced zlib notice (D3) and `X.h`'s `// doc:` link, then
  `#include "src/configuration/configuration.h"`, then the prerequisite includes taken
  from `qor_textshaping.h` in aggregate order up to and including `X.h`, then
  `namespace qor{ namespace textshaping{ ... }}//qor::textshaping`.
- `X.h` keeps declarations only: typedefs, structs, enums, `#define`s, `extern` data
  and function declarations, inside the namespace.
- `X.cpp` is added to `CMakeLists.txt`.
- Whatever moves is de-staticised: `static` becomes external linkage and is declared
  in `X.h`.

**Everything with a body moves.** The 144 `qor_pp_forceinline`/`static` function
definitions and the 31 `static`/`static constexpr` data tables leave the headers; data
comes back as an `extern` declaration in `X.h` and a sized definition in `X.cpp`.
Headers keep the compile-time constants that array sizes and initialisers depend on —
named and unnamed enums, macros, typedefs. Accepted consequence: no inline definition
survives in a header, so inlining is per-TU only.

**Declaration ownership.** `api.h` is the single source for public declarations;
subsystem headers declare only internal helpers. Public declarations duplicated into a
subsystem header (`kbts_DecodeUtf8`/`kbts_EncodeUtf8`/`kbts_DecodeUtf16` in
`codec/utf.h`, `kbts_FontCoverageTest*` in `core/types.h`) are dropped from the header
and kept in `api.h`. Every function defined in a `.cpp` must see its declaration:
public ones through `api.h`, internal ones through the matching header. `api.h` and
`definitions.h` gain include guards and their missing
`docs/src/qor/essentials/text/shaping/api.md` and `definitions.md`.

**Fixes carried along.**

- `engine/pipeline.h` declares `kbts__script_properties kbts__ScriptProperties[];` as a
  sizeless definition. MSVC accepts it as an extension; clang rejects it, then reports
  it against the definition in `pipeline.cpp`. It becomes `extern`.
- `codec/utf.cpp` carried `engine/pipeline.h`, `ucd/tables.h` and
  `segment/classification.h`, and mixed a `src/qor/...` include path with the relative
  `"../..."` form used beside it. The UCD and classification includes are dropped and the
  path normalised; `engine/pipeline.h` must stay, because `core/types.h` — a prerequisite
  of `utf.h` — references its feature-set symbols, so `utf.cpp` cannot shrink to utf's own
  dependencies. That transitive pull is the case the aggregate-order rule below exists for.
- `qor_textshaping_impl.cpp` carries an empty namespace block, a stale "until Step D"
  comment and no trailing newline.
- `qor_textshaping.h` carries a dead `#undef KBTS_X_FEATURES` and the original
  `KB_TEXT_SHAPE_INCLUDED` guard.

**Drift driver.** The ported module exports nothing — `KBTS_EXPORT` is gone and
`CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS` is off — so no tool can currently run the copy and
the goldens cannot be checked against it. This is what makes the oracle strategy's
"goldens work at every transformation stage" true:

- `golden.cpp` stays reference-only.
- A second executable (`golden_ported.cpp`) compiles the ported implementation sources
  and emits the same output. The source list is held in a CMake variable so the shared
  library and the drift executable cannot drift apart.
- Goldens are committed under `test/data/goldens/`, produced by the reference tool over
  the corpus (the five `sample-font-*.ttf` and representative text runs).
- Step D is green only when the drift output matches the committed goldens. Step G turns
  the comparison into a QORTest case.

**Sequence and end state.** Transform the extracted headers in the order they are
`#include`d in `qor_textshaping.h` (the aggregate's dependency-order block, ~Ln 1871
onward), not subsystem by subsystem. Following the aggregate order is what keeps each new
`.cpp` free of extra includes: when `X` is converted, every header before `X.h` in the
aggregate is already declarations-only, so the prerequisite includes `X.cpp` takes "in
aggregate order up to and including X.h" satisfy all of `X`'s dependencies with nothing
left over. Converting out of order forces `X.cpp` to reach past that list for the
transitive dependencies of headers that are not yet declarations-only — the
`codec/utf.cpp` case, where `core/types.h` pulled `engine/pipeline.h` symbols back in.
After
each header: the new TU compiles, `qor_textshaping.h` still compiles, and the goldens
still match. `qor_textshaping.h` remains the module's include-everything aggregate, now
declarations-only, and is exercised by the drift driver, which includes it, rather than
by an implementation TU. `qor_textshaping_impl.cpp` is deleted once the last header is
converted, having nothing left to compile. `status.md` is updated as each header converts, and
every non-QOR allocation site (`KBTS_MALLOC`/`KBTS_FREE`, `kbts__DefaultAllocator`) is
marked as it moves and added to the consolidated D4 list.

Note: `cmake/flags.cmake` only raises MSVC to `/W4` when `CMAKE_BUILD_TYPE` is `Debug`,
which the Visual Studio generator never sets, so "compiles" here means no errors at the
default level; warnings stay in `status.md`'s known-noise list.

### E. Deduplicate any code in qor_textshaping which replicates functionality already in qor_unicode

Take a dependency on `qor_unicode` as necessary. `qor_unicode` already ships
`scripts.h`, `combiningclass.h`, `codepoint.h`, `generalcategory.h` and the
ArabicShaping / IndicPositional / IndicSyllabic / JoiningType / HangulSyllable / Jamo
data; `kb_text_shape.h` carries parallel script/language/direction enums and tables.
Decide how far to go: enum substitution, table dedup, or both. Verify the transitive
link closure before assuming the dependency is cycle-free (`qor_textshaping ->
qor_unicode` mirrors what `qor_text` already does).

Design and accepted decisions: `src/qor/essentials/text/Shaping_StepE_design.md`
— seam is an adapter over `qor::unicode::UCDFunctions` (table dedup, enums kept
as vocabulary); Q1-Q4 accepted 20 Dec 2026; segmentation is owned entirely by
qor_textshaping (section 5.5).

Progress (20 Dec 2026): **E1-E6 complete**.
E1 built the reference-only equivalence sweep (`shaping/ucd_sweep.cpp`, target
`qor_textshaping_ucd_sweep`) and committed its report to
`test/data/ucd_sweep_report.txt`, classifying every table A / B1 / B2 (see
`shaping/status.md`). E2 wired `qor_unicode` into `qor_textshaping` and
`qor_textshaping_golden_ported`; build green, goldensweep green (34/34). E3
substituted three bucket-A accessors onto a file-static `UCDFunctions` adapter
instance — CombiningClass, JoiningType (6-entry re-index map), MirrorCodepoint
(0-for-no-mirror conversion) — drift-checked green (34/34). A follow-up gap tool
(`shaping/ucd_gap_analysis.cpp`) resolved the remaining bucket-A gaps: the three
re-indexed tables (WordBreakClass, LineBreakClass, BidirectionalClass) were
reclassified B2 (their KBTS subdivisions are not recoverable from qor_unicode) and
stay as shaping-local data; ScriptExtension remains A pending E5.

E4 built a reference-only recoverability analysis (`shaping/ucd_e4_analysis.cpp`,
target `qor_textshaping_ucd_e4_analysis`, report `test/data/ucd_e4_report.txt`)
that decides, per bucket-B1 table, whether the KBTS table is an exact function of
qor_unicode data across 0x0..0x10FFFF. None of the four B1 tables (decomposition,
flags, syllabic info, grapheme break) is exactly reproducible, so all four are
reclassified B2 and kept — Step E substitutes no B1 table and deletes none.
Decomposition diverges in both directions (6 KBTS-only entries including U+2011,
whose UCD 18 decomposition is compatibility-only, and 4 canonical decompositions
KBTS lacks); flags bits 1/5/6 are exact but bit0 diverges at three Arabic
codepoints and four bits have no UCD property; syllabic info and grapheme break
are not consistent functions of the UCD Indic/GCB properties plus script. The E1
sweep's flags match counts for bits 1/5/6 were understated by a comparison bug in
`ucd_sweep.cpp`; the E4 analysis supersedes them. Build green, goldensweep green
(34/34).

E5 derived `TSGetUnicodeScriptExtension` from qor_unicode (design 5.3): a
reference-only tool (`shaping/ucd_e5_analysis.cpp`, target
`qor_textshaping_ucd_e5_analysis`) proved every codepoint resolves to a single
TS_script with a clean 1:1 script->TS_script identity (178 scripts, 0 gaps). A
generated 178-entry `TSScriptIdentities[]` mapping and binary-search
`TSMapScriptIdentity` were added to `ucd/tables.cpp`; the accessor now derives
extensions from mapped scripts and locates the matching sorted run in the retained
`TSScriptExtensions[486]` (the break engine still reads it; `break_engine.cpp`
unchanged). Single-script spans pack directly; multi-script spans sort a bounded
32-entry list; unmapped scripts fall back to DONT_KNOW. Pass-2: 1114110/1114112
exact, 0 set mismatches; the only divergences are the noncharacters U+10FFFE/
U+10FFFF (benign — they carry no script in real text and do not affect script
breaking). Build green, goldensweep green (34/34).

E6 deleted the eight retired page-index/data arrays (JoiningType,
CombiningClass, ScriptExtension, MirrorCodepoint) from `ucd/tables.cpp` and their
externs from `ucd/tables.h`; a pre-deletion grep proved each was referenced only by
its own definition and extern. `tables.cpp` shrank 842759 -> 614093 bytes; the four
derived accessors, the retained `TSScriptExtensions[486]` and all helper/macro
declarations stay. The contract doc (`docs/src/qor/essentials/text/shaping/ucd/
tables.md`) was rewritten for the adapter seam and the script-identity mapping. All
four reference-only analysis tools still build against the shrunken TU. Build green,
goldensweep green (34/34).

### F. Examine the potential API exposed by qor_textshaping

Decide what to export with `qor_pp_module_interface(QOR_TEXTSHAPING)`. Possibly
refactor or wrap some functionality to get a clean coherent library interface.
Deferred decisions (D2): input type (`qor::String` / codepoint sequence / both),
output shape (glyph IDs vs glyph + position/advance clusters), streaming-context API
vs class-based wrapper, thread-safety stance. Class-level export markers must use the
non-`_gcc` form on MSVC.

### G. Add tests of the qor_textshaping interface to QORTest

Tests live under `test/text/` mirroring `src/`, file names `test_<thing>.cpp`,
registered in the owning test `CMakeLists.txt`. The drift suite compares transformed
output against the committed goldens (Oracle strategy). Latin and script fixtures
both exist — the 34-case corpus in `test/data/goldens/corpus.tsv`, driven by
`tools/goldensweep`. A green run is `[OK](n/n)` plus exit 0
from the executable's own build directory.

## 2. Add as much of the missing OpenType functionality as possible (deferred, D5)

Scope is built from the limitations documented in `kb_text_shape.h` Ln 1543-1575:

- **LANGUAGE SUPPORT** (Ln 1544-1548): Zawgyi (no standardised OpenType feature set);
  Syriac (Abbreviation Mark U+070F unsupported); Egyptian Hieroglyphs; word breaking
  for languages needing word dictionaries (CJK).
- **FONT SUPPORT** (Ln 1550-1561): Indic1-model fonts (e.g. `beng` fails, `bng2`
  works); traditional Arabic Windows 3.1 fonts; Thai/Lao PUA pre-OpenType fonts;
  generally less font tolerance than HarfBuzz.
- **OTHER LIMITATIONS** (Ln 1563-1575): no hinting; no explicit direction control
  characters (U+202A-202E, U+202C, U+2066-2069; see UAX #9).

This step also intersects the deferred items in `docs/qor_unicode_review.md`
(variation sequence application, case-fold sequence driver, UAX #29 segmenters).
Which module owns segmentation was settled on 20 Dec 2026: `qor_textshaping`
owns it entirely (`Shaping_StepE_design.md` section 5.5), so the UAX #29
segmenters stay out of qor_unicode permanently.