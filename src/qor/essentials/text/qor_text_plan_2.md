# Implementation plan — move the script vocabulary to `qor_unicode`

Source: `docs/qor_text_opportunities.md` §7 item 2, decision **Q-1** (§8).
Date: 21 Dec 2026.
Predecessor: §7 item 1 (`qor_codec`) — delivered.
Successor: §7 item 3 (`qor_textsegment` carve). **This move must land first**, so the
carve and `qor_textshaping` both pick the vocabulary up from one place.

---

## 1. Goal

Move `qor_textshaping`'s ported script vocabulary — the ordinal `TS_script`, the
OpenType `TS_script_tag`, their two enums and the `QOR_PP_TS_SCRIPT_TAG_*` constants —
plus the tag→script lookup, into `qor_unicode`, **unmodified**. No value-space change,
no Cuneiform subdivision loss, no behaviour change. `qor_textshaping` keeps compiling
through a re-export; `qor_textsegment` (the next step) will read the same vocabulary
from `qor_unicode`.

This is Q-1's *ultra-narrow re-home*. The types are **not** re-typed onto
`qor::unicode::script`. `qor_unicode` ends up holding two script vocabularies side by
side — its UCD-faithful tag-valued `script` (`unicode/scripts.h:29`) and this ordinal
`TS_script` — and the consolidation stays deferred (§8 of the opportunities doc).

## 2. What moves

| Symbol | Current home | Notes |
|---|---|---|
| `TS_script_tag` (`typedef uint32_t`) | `shaping/definitions.h:1717` | |
| `TS_script_tag_enum` + `QOR_PP_TS_SCRIPT_TAG_*` | `shaping/definitions.h:1718-1898` | 178 tags + `DONT_KNOW`/`DEFAULT`/`DEFAULT2`; move verbatim |
| `TS_script` (`typedef uint32_t`) | `shaping/definitions.h:1900` | |
| `TS_script_enum` + `QOR_PP_TS_SCRIPT_*` | `shaping/definitions.h:1901-2082` | 178 ordinals + `DONT_KNOW`/`COUNT` + `DEFAULT`/`DEFAULT2`; move verbatim |
| `QOR_PP_TS_FOURCC` macro | `shaping/definitions.h:35` | moves with the tag constants — see §4.2 |
| `TS_ScriptTagToScript` | def `shaping/engine/pipeline.cpp:523-707`, decl `shaping/api.h:181` | the "script detection" lookup; a self-contained switch over the two moved vocabularies |

The enum *type names* `TS_script_enum` / `TS_script_tag_enum` are referenced nowhere
outside their own definitions, so only the typedefs and enumerators actually matter to
call sites — but all four names move so the vocabulary is complete.

## 3. What stays in `qor_textshaping`, and why

| Symbol | Why it stays |
|---|---|
| `TS_ScriptDirection` (`engine/script_shaper.cpp:69`) | returns `TS_direction`; lands in `qor_textsegment` beside `TS_direction` at §7 item 3 (Q-7) |
| `TS_ScriptIsComplex` (`engine/script_shaper.cpp:57`) | reads `TSScriptProperties` (script→shaper), a shaping table |
| `TSScriptIsWeak` (`engine/script_shaper.cpp:38`) | shaping-internal helper, currently no callers; uses the re-exported enumerators |
| `TSIndicScriptFromScript` (`core/types.cpp:168`) | engine-internal, maps to `TSindic_script` |
| `TSScriptProperties` / `TSscript_properties` (`engine/pipeline.cpp:341`, `engine/pipeline.h:395-401`) | shaping shaper table, sized by `QOR_PP_TS_SCRIPT_COUNT` |
| `TSScriptIdentities` / `TSMapScriptIdentity` / `TSScriptExtensions` (`ucd/tables.cpp:70,5001,5183`) | the E5 bridge from qor script tags to uint8 `TS_script` ids; shaping-local |
| `GuessTextProperties*` (`segment/text_properties.cpp`) | moves with `segment/` at §7 item 3 |
| `ShapeOther::ScriptDirection/ScriptIsComplex/ScriptTagToScript` (`interface/shape_other.*`) | the exported shaping API surface; bodies unchanged |

## 4. Design decisions

### 4.1 Namespace and reachability

The moved symbols keep their exact names and values and live in `qor::unicode`.
`qor_textshaping` must still see `TS_script`, the enumerators and `TS_ScriptTagToScript`
**unqualified**, so every existing call site compiles untouched.

A plain `using` of an unscoped enum does **not** bring its enumerators into scope
(verified: MSVC rejects `E_X` with C2065 after `using A::E_enum;`). The re-export
therefore uses C++20 `using enum` for the enumerators and `using` for the typedefs,
enum types and function. Verified to compile clean on MSVC `/std:c++20 /W4` and
`clang++ -std=c++2a -Wall -Wextra -Wpedantic`:

```cpp
// shaping/definitions.h
#include "src/qor/essentials/text/unicode/scripts_ts.h"

namespace qor{ namespace textshaping{

    using qor::unicode::TS_script;
    using qor::unicode::TS_script_tag;
    using qor::unicode::TS_script_enum;
    using qor::unicode::TS_script_tag_enum;
    using enum qor::unicode::TS_script_enum;
    using enum qor::unicode::TS_script_tag_enum;
    using qor::unicode::TS_ScriptTagToScript;

    // ... everything else in definitions.h is unchanged ...
}}
```

C++20 is guaranteed tree-wide: `CMakeLists.txt:7-8` sets `CMAKE_CXX_STANDARD 20` with
`CMAKE_CXX_STANDARD_REQUIRED ON`, so MSVC receives `/std:c++20` and clang/gcc receive
`-std=c++2a`. `using enum` is therefore safe on every toolchain the project builds with.

### 4.2 The `QOR_PP_TS_FOURCC` macro

`QOR_PP_TS_FOURCC` (`definitions.h:35`) packs four chars with the **first** argument in
the low byte — the reverse of `qor::unicode::make_tag` (`scripts.h:15`). It is **not** a
drop-in for `make_tag` (the Step E design already contrasts the two). The tag constants
must keep `QOR_PP_TS_FOURCC(...)` verbatim, so:

- define `QOR_PP_TS_FOURCC` in the new `scripts_ts.h` as a byte-identical copy of
  `definitions.h:35`;
- **delete** `definitions.h:35`;
- `definitions.h` includes `scripts_ts.h`, so the language and feature tag enums that
  remain in shaping still see the macro.

One definition, no redefinition. `QOR_PP_TS_FOURCC` is used only inside `definitions.h`
(script, language and feature tags), so nothing else is affected.

### 4.3 New files in `qor_unicode`

- **`unicode/scripts_ts.h`** — the moved vocabulary plus the `TS_ScriptTagToScript`
  declaration. The function is exported with `qor_pp_module_interface(QOR_UNICODE)` —
  the free-function export pattern already used by `fullcase.h:17` and
  `collation.h:16` — so the header includes `"src/configuration/configuration.h"` first.
  Carries `// doc: docs/src/qor/essentials/text/unicode/scripts_ts.md`.
- **`unicode/scripts_ts.cpp`** — the `TS_ScriptTagToScript` definition, the switch moved
  verbatim from `engine/pipeline.cpp:523-707`. Same `// doc:` line. Added to the
  `qor_unicode` source list in `unicode/CMakeLists.txt`.

Name rationale: keeps the `scripts` stem beside the existing `scripts.h`; `ts` marks the
ported TS/KBTS vocabulary, distinct from the UCD-faithful `qor::unicode::script`. The
name is trivial to adjust if the team prefers another.

`unicode/scripts.h` and its contract doc are **not** touched — the two vocabularies
coexist exactly as Q-1 accepts.

Skeleton of `scripts_ts.h`:

```cpp
// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/scripts_ts.md

#ifndef QOR_PP_H_TEXT_UNICODE_SCRIPTS_TS
#define QOR_PP_H_TEXT_UNICODE_SCRIPTS_TS

#include "src/configuration/configuration.h"
#include <stdint.h>

#define QOR_PP_TS_FOURCC(A, B, C, D) ((uint32_t)(A) | ((uint32_t)(B) << 8) | ((uint32_t)(C) << 16) | ((uint32_t)(D) << 24))

namespace qor{ namespace unicode{

    typedef uint32_t TS_script_tag;
    enum TS_script_tag_enum
    {
        // verbatim from shaping/definitions.h:1718-1898
    };

    typedef uint32_t TS_script;
    enum TS_script_enum
    {
        // verbatim from shaping/definitions.h:1901-2082
    };

    qor_pp_module_interface(QOR_UNICODE) TS_script TS_ScriptTagToScript(TS_script_tag Tag);

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_SCRIPTS_TS
```

## 5. Steps

Each step leaves the tree building; the re-export of `TS_ScriptTagToScript` and the
removal of its old definition must land together (step 3).

1. **Add the vocabulary to `qor_unicode`.**
   - Create `unicode/scripts_ts.h` (skeleton above; enums copied verbatim from
     `definitions.h:1718-1898` and `:1901-2082`).
   - Create `unicode/scripts_ts.cpp` with the `TS_ScriptTagToScript` definition moved
     verbatim from `engine/pipeline.cpp:523-707`.
   - Add `scripts_ts.cpp` to the `add_library(qor_unicode SHARED ...)` source list in
     `unicode/CMakeLists.txt`.
   - Create `docs/src/qor/essentials/text/unicode/scripts_ts.md`.
   - Build `qor_unicode`; it must compile and export the new function.

2. **Re-point `qor_textshaping` at the vocabulary (types only).**
   - In `shaping/definitions.h`: add `#include "src/qor/essentials/text/unicode/scripts_ts.h"`
     at the top (after the include guard, before the namespace); delete the
     `QOR_PP_TS_FOURCC` definition at line 35; delete the type definitions at
     `:1717-1898` and `:1900-2082`; add the six type/enum `using` lines and the two
     `using enum` lines inside `namespace qor::textshaping` (§4.1), but **not** the
     function re-export yet.
   - `TS_ScriptTagToScript` stays declared in `api.h:181` and defined in
     `engine/pipeline.cpp`; it now references the re-exported `TS_script` /
     `TS_script_tag`. Build `qor_textshaping`; every call site must compile unchanged.

3. **Move the script-detection lookup.**
   - Add `using qor::unicode::TS_ScriptTagToScript;` to the re-export block in
     `definitions.h`.
   - Delete the declaration at `shaping/api.h:181`.
   - Delete the definition at `shaping/engine/pipeline.cpp:523-707`.
   - `interface/shape_other.cpp:38-41` (`ShapeOther::ScriptTagToScript`) is unchanged —
     its unqualified call now resolves to the re-exported `qor::unicode` function.
   - Build `qor_textshaping`.

4. **Build and verify.** Build the whole tree (`qor_unicode`, `qor_textshaping`, the
   reference-only analysis tools, `QORTest`). Run `QORTest` from its build directory —
   expect `[OK](n/n)` and exit 0. Confirm the golden drift suite
   (`test/text/test_shape_goldens.cpp`, the 34-case oracle) passes: it prints
   `Run.Script` as an int, and the move preserves values, so the committed goldens must
   match byte-for-byte. Also confirm `qor_textshaping_ucd_sweep` /
   `qor_textshaping_ucd_e5_analysis` still build (they compile `ucd/tables.cpp`, which
   reaches `TS_script` through `definitions.h`).

5. **Update documentation** (§6).

6. **(Recommended) add a focused `qor_unicode` test** for `TS_ScriptTagToScript` —
   e.g. cases in `test/text/test_unicode_functions.cpp` or a new
   `test/text/test_unicode_scripts.cpp` registered in `test/CMakeLists.txt`. Coverage
   already exists through `test_shape_other.cpp:132-134`
   (`shapeOtherScriptTagToScriptMapsLatin`), so this is belt-and-braces.

## 6. Documentation

- New: `docs/src/qor/essentials/text/unicode/scripts_ts.md` — contract for the moved
  vocabulary and the lookup; state that it coexists with `qor::unicode::script` and that
  consolidation is deferred.
- `docs/src/qor/essentials/text/shaping/definitions.md` — the script tag/script enums and
  `QOR_PP_TS_FOURCC` no longer live here; record the re-export.
- `docs/src/qor/essentials/text/shaping/api.md` — drop the `TS_ScriptTagToScript` entry.
- `docs/src/qor/essentials/text/shaping/engine/pipeline.md` — drop the
  `TS_ScriptTagToScript` entry.
- `docs/src/qor/essentials/text/unicode/scripts.md` — one line noting a second, ordinal
  script vocabulary (`TS_script`) now coexists in the module.
- `src/qor/essentials/text/status.md` — note the script-vocabulary move under `unicode`
  / `shaping`.
- `shaping/qor_textshaping.h:1531-1537` carries a KBTS doc block for
  `TS_ScriptTagToScript`; add a note that the function now lives in `qor_unicode`
  (documentation only — the block is not a declaration; the real declarations come from
  `api.h`, which `qor_textshaping.h:1868` includes).

Per the comment conventions, read each doc before editing it and update it in the same
change; a doc that contradicts the code is worse than none.

## 7. Verification

- Full build green (all targets, including the reference-only analysis executables).
- `QORTest` green: `[OK](n/n)`, exit 0, run from its own build directory.
- Golden oracle unchanged: `test_shape_goldens` matches the committed goldens
  byte-for-byte (values are preserved, so any diff would mean drift).
- `ShapeOther::ScriptTagToScript`, `ScriptDirection`, `ScriptIsComplex` still pass their
  existing cases in `test/text/test_shape_other.cpp`.
- No enumerator or typedef value changed — spot-check `QOR_PP_TS_SCRIPT_COUNT`,
  `QOR_PP_TS_SCRIPT_DONT_KNOW` and a `QOR_PP_TS_SCRIPT_TAG_*` constant against the
  pre-move values.

## 8. Risks and notes

- **Value preservation is the whole point.** The enums move verbatim; `TS_script` stays
  `uint32_t`; `TS_ScriptTagToScript` keeps its `default: break;` (returns `DONT_KNOW`).
  Any golden diff is a bug, not a re-baseline.
- **The re-export is the load-bearing mechanism.** If `using enum` were unavailable the
  move would need ~356 per-enumerator re-exports; it is available (C++20 tree-wide) and
  verified on both toolchains.
- **`definitions.h` gains its first `#include`.** It is currently include-free and relies
  on the TU including `configuration.h` first; via `scripts_ts.h` it now pulls in
  `configuration.h` and `<stdint.h>` transitively. This is harmless (every TU already
  includes `configuration.h` first) and makes the header more self-contained.
- **Do not touch `qor::unicode::script` or `scripts.h`.** The two vocabularies coexist by
  design (Q-1); consolidating them is a deferred value-space change (§8).
- **Ordering.** This lands before the `qor_textsegment` carve (§7 item 3) so the carve and
  shaping both resolve the vocabulary from `qor_unicode`. `TS_ScriptDirection` /
  `TS_ScriptIsComplex` are deliberately left behind for that step (Q-7).