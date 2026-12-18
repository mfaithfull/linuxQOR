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
- The corpus starts Latin-only (the five `sample-font-*.ttf` already in `test/data`),
  exercising GSUB/GPOS/kern/ligature paths; script fixtures are added when D3 fonts land.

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

### D. Every extracted header can now be given a .cpp file

The `.cpp` carries the QOR boilerplate and the prerequisite includes as determined by
`qor_textshaping.h`, and is added to `CMakeLists.txt` as a new TU that must compile.
Function implementations move into the `.cpp` inside the `qor::textshaping` namespace
with declarations in the extracted header. Functions that cross a TU boundary are
de-staticised as they move. The new TU must still compile, and the goldens must still
match. Mark non-QOR allocation sites here (D4).

### E. Deduplicate any code in qor_textshaping which replicates functionality already in qor_unicode

Take a dependency on `qor_unicode` as necessary. `qor_unicode` already ships
`scripts.h`, `combiningclass.h`, `codepoint.h`, `generalcategory.h` and the
ArabicShaping / IndicPositional / IndicSyllabic / JoiningType / HangulSyllable / Jamo
data; `kb_text_shape.h` carries parallel script/language/direction enums and tables.
Decide how far to go: enum substitution, table dedup, or both. Verify the transitive
link closure before assuming the dependency is cycle-free (`qor_textshaping ->
qor_unicode` mirrors what `qor_text` already does).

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
output against the committed goldens (Oracle strategy). Latin fixtures exist now;
script fixtures are added when D3 fonts land. A green run is `[OK](n/n)` plus exit 0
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
(variation sequence application, case-fold sequence driver, UAX #29 segmenters);
which module owns segmentation is an open question to settle before starting.