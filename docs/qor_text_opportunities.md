# Text module opportunities — 21 Dec 2026

Maps what functionality is still missing across `qor_textshaping`, `qor_unicode` and
`qor_text`, and what blocks each item. Supersedes the "Missing functionality" list in
`docs/qor_unicode_review.md` (17 Dec 2026), which predates the completion of shaping
Steps E, F and G.

Method: three read-only module surveys (one explorer per module), then reconciliation
against the shaping plan and the two Step E/F design documents. Every claim below is
traceable to a `file:line`.

**Decisions D-1 to D-5 and Q-1 to Q-7 were accepted on 21 Dec 2026** (section 8).
Sections 3, 4 and 7 are written against the resulting module topology. One item stays
open: consolidating the two script vocabularies, deferred until test data exists.

---

## 1. What each module owns today

| Module | Owns | Maturity |
|---|---|---|
| `qor_text` | `qor::String` (= `UTF8String`, `strings/strings.h:44`), four other string classes, the codepage registry (9 pages of ~120 declared), UTF-8/UTF-16 iterators, buffers | Good; codepage layer thin |
| `qor_unicode` | UCD 18.0.0 data, 20 codepoint-level accessors, string-level full case mapping, case folding, UCA collation, decimal parsing | Complete for its scope. Segmenters **permanently out of scope** (`Shaping_StepE_design.md` §5.5) |
| `qor_textshaping` | OpenType shaping (GSUB/GPOS/kern/marks/variations), font loading, and **all segmentation**: grapheme (UAX #29 GCB), word (UAX #29 WB), line (UAX #14 + Japanese kinsoku) | Steps 0, 1 (A–G incl. E) complete; 34-case golden oracle, 50 QORTest cases |

The three modules are each other's missing pieces, and **none of the seams is wired**:

- `qor_text` links `qor_module qor_host qor_reporting qor_unicode` (`text/CMakeLists.txt:32`) — **no shaping**.
- `abstractstring.h` calls `qor::unicode::FullCaseMapping` (`abstractstring.h:1053`) but never `CaseFoldMapping`, never `CollationSortKey`/`CollationCompare`, never anything in shaping.
- `qor_unicode` cannot own segmentation, so every String-level segmentation feature must arrive through shaping.
- `qor_textshaping` deliberately takes raw buffers, not `qor::String` (Step F D2, cycle constraint), so the bridge has to be built on the `qor_text` side.

### Dependency facts (verified)

- `qor_textshaping` links `qor_module qor_host qor_reporting qor_current qor_unicode` (`shaping/CMakeLists.txt:105`). Nothing links back into `essentials/text`.
- **`qor_text -> qor_textshaping` is acyclic** (`Shaping_StepF_design.md` §6; `Shaping_StepE_design.md` §10 item 2). Step F explicitly anticipated it: "Adding shaping methods to `AbstractString` adds a `qor_text -> qor_textshaping` link. Cycle-safe today."
- **Hard constraint:** `qor_textshaping` must never link `qor_text` (Step F R4), or the two become a cycle.
- Known duplication that constrains any codec work: shaping's `codec/utf` (`TS_DecodeUtf8/16`, `TS_EncodeUtf8`) duplicates `qor_text`'s codepage UTF codecs, not qor_unicode's (`Shaping_StepE_design.md` §11).
- Two TTF parsers coexist: shaping's `font/ttf_*` and `qor_ttf` (`src/components/data/formats/ttf`, Step F R6). D6 deferred convergence "until the code is fully decomposed" — **Step D is now complete**, so D6 is unblocked.

### Target topology (after D-1 to D-5, Q-1 to Q-7)

```
qor_unicode      <- qor_module qor_host qor_reporting qor_current      (unchanged links; gains the moved script vocabulary per Q-1)
qor_codec        <- qor_module ...                  codecs + codepage registry + Mib (Q-3)
qor_textsegment  <- qor_unicode, qor_codec          segmentation, break vocabulary, Bidi_Class table, script->direction (Q-2, Q-7)
qor_bidi         <- qor_unicode                     UAX #9 resolution, reading qor_unicode's BIDI_CLASS (Q-6)
qor_textshaping  <- qor_textsegment, qor_unicode, qor_codec            OpenType engine + fonts
qor_text         <- qor_textsegment, qor_unicode, qor_codec            String classes
```

Three consequences worth stating plainly:

- **`qor_text` never depends on `qor_textshaping`.** Every Group A String-level feature is reachable through `qor_textsegment` and `qor_unicode` alone, so the String layer stays lean and shaping remains a separate consumer for UI code. This is strictly better than the option-1 link D-1 rejected.
- **`qor_textsegment` sits below `qor_textshaping`**, because the engine already calls the break engine (section 3). That direction is what makes the `definitions.h` split clean (section 4, Q-4).
- **`qor_unicode` temporarily holds two script vocabularies** — its own UCD-faithful tag-valued `script` enum (`scripts.h:29`) and the moved KBTS ordinal `TS_script`. That is the deliberate, accepted cost of Q-1's ultra-narrow re-home; consolidation is deferred (section 8).

---

## 2. Reconciling the stale review list

`docs/qor_unicode_review.md:36-62` listed eight items. Current status:

| Review item (17 Dec) | Now |
|---|---|
| String-level case folding — "Add this" | **Still absent from `qor_text`**, but `qor::unicode::CaseFoldMapping` exists and is tested (`fullcase.h:25`, `fullcase.cpp:230`, `test_fullcase.cpp`). Pure wiring. → **A1** |
| String-level titlecasing — "(Defer)" needing UAX #29 | **Unblocked.** Shaping ships UAX #29 word segmentation (`segment/break_engine.cpp:1171-1274`, `QOR_PP_TS_BREAK_FLAG_WORD`), and `case_direction_t::TITLE` is already supported by `FullCaseMapping`. The stated blocker no longer exists. → **A2** |
| Grapheme clustering — "(Defer)" | **Owned by shaping, not deferred.** GCB segmenter at `segment/break_engine.cpp:1138-1169`. Missing only on the `qor_text` side. → **A5** |
| Word segmentation — "(Defer)" | **Owned by shaping.** WB segmenter present; **no dictionaries** (CJK unsupported, `qor_textshaping.h:1544`). → **A6** + **B1** |
| Line breaking — "(Defer)" | **Owned by shaping.** UAX #14 at `segment/break_engine.cpp:376+`, kinsoku styles at `definitions.h:1189-1203`. → **A7** |
| Bidirectional algorithm — "(Defer)" | **Partially present in shaping, and not UAX #9.** → **C1**, now accepted as `qor_bidi` |
| Block enumeration / name→range reverse lookup | Still absent; 354 block names forward-only. Low value. → **A12** |
| Variation sequence application — "(Defer - needs shaping)" | Shaping does NFD + selective recomposition internally (`engine/shaping_ops.cpp`) but exports nothing string-level. → **A13** |

The review's *Correctness* section is also largely stale: `decompose_compatibility` is implemented (`ucdfunctions.cpp:188`, 3901 entries), `EAST_ASIAN_WIDTH` is in the property enum (`unicodeproperty.h:34`), the virtual destructors exist (`func.h:88`), the hardcoded 14.0 default-ignorable list is gone, and the test count is 54 not 19. Only the `eastasian_width` cell-count collapse (`ucdfunctions.cpp:85-92`) and the doc/comment discipline notes still stand.

---

## 3. Group A — closeable now (no new resources)

| # | Gap | What exists | What's missing | Blocker |
|---|---|---|---|---|
| **A1** | String-level case folding / caseless comparison | `CaseFoldMapping` (SIMPLE/FULL/TURKIC_*), tested at codepoint level | Nothing in `abstractstring.h`; no case-insensitive `==`/`<` | None. Mirror the existing `CaseMapped` pattern (`abstractstring.h:1049`) |
| **A2** | String-level **titlecase** | `FullCaseMapping` already handles `TITLE`; word segmentation lands in `qor_textsegment` | **Delivered** (qor_text_plan_7, 22 Dec 2026): `ToTitle`/`ToTitle(locale)` via the exported `TitleCaseMapping` driver; stale comment retired | None remaining |
| **A3** | Collation-aware String comparison / sorting | `CollationSortKey`, `CollationCompare` (DUCET 18.0.0 root, Tertiary) | No collation path in `AbstractString`; `CodePointCompare` (`:252`) is codepoint-order only | None for root collation. CLDR tailoring is **B2** |
| **A4** | String-level Unicode normalization (NFC/NFD/NFKC/NFKD) | Per-codepoint `normalize` (`func.h:99`); shaping does NFD internally | No string-level driver anywhere; `normalize` allocates a `std::vector` per codepoint (`ucdfunctions.cpp:311`) | None. **D-5 accepted:** driver lives in `qor_text`, driving `qor_unicode` |
| **A5** | Grapheme-aware iteration / cursor movement | GCB segmenter; `UTF8Iterator` is codepoint-aware only (`iterators/utf8iterator.h:90-100`) | **Delivered** (qor_text_plan_8b, 23 Dec 2026): `Graphemes()` via exported `GraphemeBreakPositions`; a cluster may span codepoints, no token filtering, script-independent (no CJK caveat); CR+LF is one cluster (GB2). Cursor movement deferred | `qor_textsegment` (satisfied by the carve). The "fix distance first" prerequisite is a mischaracterisation — `distance` is pointer-distance by design and load-bearing (D165, `utf8iterator.md`); the iterators are untouched |
| **A6** | Word segmentation at String level | WB segmenter; `Tokenize`/`Split` are delimiter-only (`abstractstring.h:502/598`) | **Delivered** (qor_text_plan_8a, 23 Dec 2026): `Words()` via exported `WordBreakPositions`/`IsWordToken`; filters to letter/digit-bearing tokens (A6-D1) | `qor_textsegment`. **Caveat:** wrong for CJK without **B1** — documented in `abstractstring.md` + `segmentation.md` |
| **A7** | Line breaking at String level | UAX #14 + kinsoku in shaping; `Lines()` (`:548`) is newline-only | **Delivered** (qor_text_plan_8a, 23 Dec 2026): `BreakLines()` via exported `LineBreakPositions` (UAX #14 segmentation, NORMAL kinsoku style) | `qor_textsegment`. Width-aware fitting gap closed by `DisplayWidth()` (A11-D3, cell-width model over the raw East_Asian_Width); the greedy fitting itself remains a separate future item |
| **A8** | Script / direction detection at String level | `GuessTextProperties*` (moves with `segment/`); `TS_ScriptDirection`/`TS_ScriptIsComplex` live in `engine/script_shaper.cpp:57,69`, `TS_ScriptTagToScript` in `engine/pipeline.cpp:523` | **Delivered** (qor_text_plan_9, 23 Dec 2026): `Script()`/`Direction()` via the exported `GuessTextProperties` driver (`textproperties.h`); a mono-script first-strong guess, `Direction()` is a base-direction guess not UAX #9, no String-level `IsComplex()` (shaping-internal; `qor_text` must not link `qor_textshaping`) | **Q-1/Q-7 accepted:** the script types move unmodified to `qor_unicode`; `TS_ScriptDirection` lands in `qor_textsegment` beside `TS_direction`. No new resources needed |
| **A9** | Codepage completeness | 9 pages implemented (`qor_text.cpp:17-35`) of ~120 in `Mib` (`codepagebase.h:13-123`) | ~110 pages; no MBCS/DBCS logic at all | `qor_codec` (D-3/Q-3) gives the room; implementation volume, not a resource |
| **A10** | Transcode best-fit and target validation | `ConversionPolicy::Strict` validates the **source** round-trip only (`abstractstring.h:1183`) | No target-side validation; unmapped codepoints silently become `'?'`/U+FFFD (`c.cpp:20`, `isolatin1.cpp:547`) | None. Transliteration maps are **B** |
| **A11** | Raw East_Asian_Width access | Ordinal reachable via `property(cp, EAST_ASIAN_WIDTH)` | **Delivered** (qor_text_plan_9, 23 Dec 2026): `EastAsianWidths()` via the exported driver + `east_asian_width_t` enum in `func.h`; the raw six-value property (N/Na/W/F/H/A), the collapsed `eastasian_width()` stays beside it; unblocks A7's width-aware fitting | None remaining. Context-aware overload is consumer policy, deferred. Matters for A7 and UI width |
| **A12** | Unicode_1_Name / character name lookup | Generator reads UnicodeData fields 2,3,5,8,12-14 only | Field 1 never read | Generator change (`tools/ucd-tables/gen_ucd_tables.py`). Low value unless something needs it |
| **A13** | Variation sequence application | `standardized_variant` returns description + environments (`func.h:131`) | Nothing resolves or applies a variant | None resource-wise; needs a decision on which module owns it |
| **A14** | Sentence segmentation | SB property data in qor_unicode (15 values) | **No segmenter anywhere** — `TS_break_flags` has GRAPHEME/WORD/LINE/DIRECTION/SCRIPT/PARAGRAPH_DIRECTION/MANUAL but no SENTENCE (`definitions.h:1148-1178`) | **D-4 accepted:** lands in `qor_textsegment` as a UAX #29 SB rule set, plus a `QOR_PP_TS_BREAK_FLAG_SENTENCE` flag |

### The accepted wiring (D-1: carve `segment/` into `qor_textsegment`)

Verified before the decision, and it holds — with one wrinkle worth stating plainly.

**What moves cleanly.** `segment/` includes only `../definitions.h`, `../api.h`,
`../core/macros.h`, `../ucd/tables.h` and `segment/classification.h` — nothing from
`font/` or `engine/`. It also references **no** `TS_font`, `TS_glyph`,
`TS_shape_context` or `TS_language` (grep over `segment/*.cpp`: no matches). So the
break engine is free of shaping's value types.

**What the carve costs.** The segmentation tables must move with it, because they are
bucket **B2** and cannot be derived from qor_unicode (`shaping/status.md:152-162`) —
roughly 138k `uint8` entries across WordBreak (36,228), LineBreak (34,820),
GraphemeBreak (28,448) and Bidirectional (38,529), i.e. the bulk of the 614 KB
`ucd/tables.cpp`.

**The wrinkle: `engine/` depends on `segment/`, not the reverse.** The shaping engine
calls the break engine directly:

- `engine/segmentation.cpp:48,151,180` — `TS_Break`, `TS_BreakEnd`, `TS_BreakBegin`
- `engine/shape_api.cpp:84`, `engine/shape_run.cpp:84` — `TS_BreakBegin` / `TS_BreakEnd`
- `engine/shape_input.cpp:203` — `TS_BreakAddCodepoint`
- `engine/run_driver.cpp:93` — reads `TS_break_flags` off `TS_shape_codepoint`
- five engine TUs include `../segment/classification.h` (`cluster.cpp:35`,
  `shaper_support.cpp:35`, `shape_config.cpp:35`, `shape_direct.cpp:35`,
  `shaping_ops.cpp:35`)

So `qor_textsegment` becomes the **lower layer** and `qor_textshaping` links it. That
is acyclic and the right direction, but it means the carve is not a deletion from
shaping — shaping keeps a dependency on the new module. Any plan that assumes
`qor_textshaping` shrinks is wrong.

**Vocabulary that must move with it.** `TS_break`, `TS_break_flags`, `TS_break_state`,
`TS_direction`, `TS_japanese_line_break_style`, `TS_break_config_flags` and
`TS_text_format` are shared between `segment/` and `engine/`. Because shaping depends
on segment, they simply live in `qor_textsegment` and shaping includes them — no shared
header needed (see Q-4 below).

**API-boundary note.** The exported interface classes return `TS_break`, `TS_run`,
`TS_glyph` from `definitions.h`, which carries no export marker. That is fine for POD
value types crossing an exported class method, but it means **no free `TS_*` function
is reachable** from outside the module (`api.h` is internal, `status.md:128-130`). Any
`qor_text` bridge must go through exported classes — `ShapeBreaking` today, and the
`qor_textsegment` equivalent after the carve.

---

## 4. Group C — module boundary changes

### C1. `qor_bidi` — accepted (D-2), Bidi_Class stays in `qor_textsegment` (Q-2)

Shaping today has **run-direction detection, not bidirectional text resolution**:

| UAX #9 piece | State |
|---|---|
| Bidi_Class data | Present, but **shaping-local B2** (`ucd/tables.cpp:3662/3922`, accessor `:4399`) because KBTS's subdivision is not a function of UCD 18's BIDI_CLASS |
| P2/P3 class resolution | **Yes** — 2-slot shift buffer implementing W3/W5/W6/W7-equivalents, NSM, EN/AN/ET coercion (`break_engine.cpp:1005-1064`), N1 neutral resolution (`:1074-1123`). `:1107-1108` concedes the digit resolution "is different from the way the Unicode standard specifies it" |
| Mirrored punctuation | **Yes**, twice — bracket pairing via `TSGetUnicodeMirrorCodepoint` (`break_engine.cpp:261/299-371`) and glyph mirroring in RTL runs (`shaping_ops.cpp:335-344`) |
| **Embedding levels** | **Absent.** No level stack; no hits for `0x202A-0x202E`, `0x2066-0x2069`, or `EmbeddingLevel` anywhere in `*.cpp` |
| **Level-based visual reordering (L1–L4)** | **Absent.** Only glyph-list reversal for whole RTL runs (`shaping_ops.cpp:1533`) |
| **Explicit direction control** | **Absent**, and documented as a limitation (`qor_textshaping.h:1561-1571`) |

`qor_bidi` owns P2/P3, P4, L1–L4, the control characters and mirroring.

**Why Bidi_Class stays in `qor_textsegment`, and the two sources coexist (Q-2, Q-6).** The B2 classification is not a guess — `test/data/ucd_sweep_report.txt` records that of 23 UCD BIDI_CLASS values, only **18 map to exactly one KBTS value**; **5 map to several**, because "KBTS maps range-interior/unassigned/CJK codepoints to NI, contradicting UCD 18's L/AL/R" (`shaping/status.md:153`). So the KBTS table cannot be re-indexed onto qor_unicode the way E3 did for JoiningType, and it must travel with the break engine into `qor_textsegment`.

Accepted: **the two sources coexist.** `qor_textsegment` keeps the KBTS B2 table for breaking's legacy direction-flush behaviour; `qor_bidi` reads qor_unicode's authoritative BIDI_CLASS property for resolution. No behaviour change, no risk to the 34 goldens, fully reversible. The duplication is recorded as a known wart to revisit once `qor_bidi` is proven — not as a problem to solve inside the carve.

### C2. Collation — keep in `qor_unicode`, expose through `qor_text`

Collation is UCA/DUCET rather than UCD data, so it is arguably a different concern. But it is small (207 lines), complete for root collation, and tested. Moving it buys nothing now. Revisit only when CLDR tailoring arrives (**B2**), at which point a locale database is needed anyway.

### C3. Normalization — `qor_text` driving `qor_unicode` (accepted, D-5)

The gap is the missing string-level driver (**A4**), not the module boundary. `qor_text`
owns the driver; `qor_unicode` keeps the per-codepoint `normalize`. Avoid the
per-codepoint `std::vector` allocation at `ucdfunctions.cpp:311` inside the driver.

### C4. `qor_codec` — accepted (D-3), registry moves too (Q-3)

`qor_text`'s codepage UTF codecs and shaping's `codec/utf` are duplicates, and **neither
module may depend on the other** (R4). Extracting `qor_codec` is the only option that
satisfies both constraints, and per D-3 it also gives room to add the ~110 missing
codepages (**A9**) and MBCS/DBCS without bloating `qor_text` sources.

**The registry moves (Q-3), and the mop-up is smaller than feared.** `TheCodePageRegistry()`
has **no production caller outside `qor_text`**. Every call site is:

- `codepage/codepageregistry.h:20` (definition, exported `QOR_TEXT`), `codepageregistry.cpp:14`
- `codepage/codepageregentry.h:20,25` (Register/Unregister)
- `abstractstring.h:921` (qor_text's own `GetCodec`)
- `test/text/test_codepageregistry.cpp` (18 call sites)

The `GetCodePage()` hits in `src/platform/os/windows/ui/{wincon,terminal,serial}` are
**unrelated** — those are `ConsoleScreenBuffer::GetCodePage`, `ConsoleInput::GetCodePage`
and console/terminal members, not the registry. So the move changes one export marker
(`QOR_TEXT` → `QOR_CODEC`), relocates the nine `CodePageRegEntry` statics in
`qor_text.cpp:27-35`, and re-points one test file at `qor_codec`.

### C5. Converge the two TTF parsers

D6 deferred this until the code was decomposed; Step D is complete. `qor_ttf` already
links `qor_text`, and the dependency rule is `components -> qor`, never
`qor -> components` (`systemPatterns.md:5`). Converging removes a second font parser and
a second place where font-loading bugs hide. Note this interacts with D-3: if font
loading moves to `qor::pipeline` + `qor_ttf`, the codec question may subsume part of it.

### C6. `definitions.h` / `api.h` split — clean, by owner (Q-4)

`definitions.h` is 2836 lines of shared TS vocabulary. Its top-level types fall into
three groups with no cross-group coupling:

| Owner | Types |
|---|---|
| `qor_codec` | `TS_decode` (2590), `TS_encode_utf8` (2597) |
| `qor_textsegment` | `TS_break` (2513), `TS_bracket` (2521), `TS_break_state` (2582), plus the class enums (`TS_unicode_bidirectional_class`, `TS_line_break_class`, grapheme/word break classes), `TS_direction`, `TS_break_flags`, `TS_break_config_flags`, `TS_japanese_line_break_style`, `TS_text_format` |
| `qor_textshaping` | `TS_font` (2429), `TS_blob_*`/`TS_load_font_state`/`TS_font_info*` (2378-2490), `TS_glyph_*` (2603, 2739, 2772), `TS_shape_codepoint*` (2695, 2715, 2729), `TS_run`/`TS_run2` (2795, 2810), `TS_shape_error`, `TS_uid`, `TS_feature_override`, `TS_variation*`, `TS_arena*`/`TS_allocator_op*` (2354-2370, 2745-2756), `TS_font_coverage_test` (2784) |

`api.h` (185 lines, 109 functions) splits along the same boundary: the `TS_Break*` /
`TS_GuessTextProperties*` declarations (154-164) go to `qor_textsegment`, the
`TS_Decode*/TS_Encode*` declarations (174-176) to `qor_codec`, and the rest stay.

**The split is clean because the dependency direction already covers the sharing.** The
apparent problem — `TS_shape_codepoint::BreakFlags` and `TS_run::Direction` are shaping
types holding segment vocabulary — dissolves once `qor_textshaping` links
`qor_textsegment`: shaping simply includes segment's headers. **No shared vocabulary
header is needed**, so the fallback ("a shared header is better than duplication") is
not required.

`TS_script` is no longer an exception either. Under Q-1's ultra-narrow re-home it moves
**unmodified** to `qor_unicode`, which both `qor_textsegment` and `qor_textshaping`
already depend on — so it stops being a segment/shaping shared type altogether and the
split is complete. The script *types* (`TS_script`, `TS_script_enum` with DONT_KNOW and
COUNT, `TS_script_tag` and the `TS_SCRIPT_TAG_*` four-char constants) move verbatim, so
no value space changes and the Cuneiform subdivision survives. What stays behind is the
deferred *consolidation* of that vocabulary with `qor::unicode::script` (section 8).

---

## 5. Group B — needs additional resources

| # | Gap | What's needed | Blocker |
|---|---|---|---|
| **B1** | Dictionary-based word breaking (CJK, Thai, Lao, Khmer, Zawgyi) | A word-segmentation dictionary. None exists anywhere in the repo — `test/data` holds 12 TTFs, goldens and two sweep reports | **Resource acquisition + licensing.** The only Group A feature genuinely blocked on something external. Lands in `qor_textsegment` |
| **B2** | CLDR locale tailoring for collation | Tailoring data + a locale database. Current implementation is fixed Tertiary, Non-ignorable, root only, no strength parameter, no alternate handling (`collation.md:110-124`) | Resource + a locale-module decision |
| **B3** | Hangul syllables in collation | Hangul is absent from the DUCET and sorts in codepoint order (`collation.cpp:58-62`) | CLDR Hangul tailoring |
| **B4** | Conformance test data | **Delivered** (qor_text_plan_5, 22 Dec 2026, `f42548bb`): `NormalizationTest.txt` (full UCD 18.0.0) and `CollationTest_NON_IGNORABLE_SHORT.txt` (the NON_IGNORABLE suite extracted from CollationTest.zip, comments stripped) are committed in `test/data` and consumed by `test_normalize_conformance.cpp` (A4, all four forms, >20000 cases) and `test_collation_conformance.cpp` (A3, tertiary-only, >200000 lines) | None — data in-tree. The full zip's other strength-level suites are not in-tree, but the shipped collation is fixed Tertiary, so the NON_IGNORABLE suite is the one it must satisfy |
| **B5** | More code pages, incl. MBCS/DBCS | ~110 pages; ShiftJIS/EUC/GB/KSC are declared in `Mib` but unimplemented and need multi-byte codec logic that does not exist | `qor_codec` (D-3) provides the room; implementation volume |
| **B6** | Font coverage for untested scripts | ~170 of 178 scripts have no golden coverage (corpus covers Latin, Arabic, Devanagari, Bengali, Thai, Myanmar, Khmer, Hebrew). Indic1-model fonts (`beng` fails, `bng2` works), traditional Arabic Win3.1, Thai/Lao PUA | Fixture fonts + per-script shaping work |
| **B7** | Hinting | No implementation; grep finds only the doc line | Substantial TrueType interpreter. Arguably out of scope |

---

## 6. Group D — hygiene (no blockers, do alongside)

- `src/qor/essentials/text/status.md:7` — "shaping - not even a prototype, nothing but experimental ports from HarfBuzz thrown at a wall" is flatly wrong: 134 code files (145 including docs and build files), Steps 0/1(A–G)/2 done, a 34-case golden oracle, 50 tests. `:9` ("unicode - a prototype with no tests") is also wrong.
- `shaping/status.md:556-557` claims `KBTS_MALLOC`/`KBTS_FREE` are "the only heap-allocation calls in the copy" — those macros **do not exist** in the port; the only heap calls are `new[]`/`delete[]` at `core/allocator.cpp:59,64`. 29 `// D4:` markers remain across 13 files, consolidated at `status.md:552-616`.
- `shaping/status.md:298` heading "Step C decomposition (in progress)" contradicts `:258-268` ("Step D is complete", "Remaining: None").
- `shaping/status.md:528/532/538` reference `segment/text_properties.h`, `segment/break_entry.h` and `core/language_ids.h` — **none exist** (only the `.cpp` files).
- `segment/purpose.md` describes the subsystem as "Internal to the module, not part of the exported interface" — it becomes a module boundary under D-1, so this must be rewritten.
- `interface/purpose.md:11` says the classes "arrive in plan steps F2-F5" — all seven are present.
- `docs/src/qor/essentials/text/unicode/ucdtables_gen.md:23-24` claims compatibility decompositions are "deliberately skipped by the generator" — contradicted by `gen_ucd_tables.py:508` and `ucdfunctions.cpp:188`.
- `Shaping_StepE_design.md:93-94/232/384-385` repeat the stale `decompose_compatibility` stub and `is_default_ignorable` claims.
- `plan.md:44` says the corpus is Latin-only; there are now 12 fonts.
- Test gaps worth closing before the Group A work lands: shaping breaking tests assert only `BreakCount >= 1`/`<= 16` with **no assertion on break flags, script or direction**; no threading tests; no CJK/Greek/Cyrillic; `CollationTest`/`NormalizationTest` conformance data landed with A3/A4 (**B4** delivered, `f42548bb`, consumed by `test_collation_conformance.cpp`/`test_normalize_conformance.cpp`); no `test_decimal.cpp`; no string-surface tests for collation or `ParseDecimal`.

---

## 7. Sequencing under the accepted topology

1. **`qor_codec` (D-3/Q-3).** Do this first. It is the only extraction that unblocks both the codec duplication and the codepage work, and everything else can proceed without touching it. The registry move is small — no external callers.
2. **Move the script types to `qor_unicode` (Q-1).** Ultra-narrow and verbatim: `TS_script`, `TS_script_enum`, `TS_script_tag` and the `TS_SCRIPT_TAG_*` constants move unmodified, plus script detection. No value-space change, no Cuneiform loss. Do this **before** the carve so `qor_textsegment` and `qor_textshaping` both pick up the moved vocabulary from one place.
3. **`qor_textsegment` (D-1).** Carve `segment/` plus its vocabulary (`TS_break`, `TS_break_flags`, `TS_break_state`, `TS_direction`, the class enums) and the B2 segmentation tables, splitting `definitions.h`/`api.h` per section 4/C6. `TS_ScriptDirection` lands here beside `TS_direction` (Q-7). `qor_textshaping` re-points at it.
4. **`qor_bidi` (D-2).** Lands after `qor_textsegment`, reading qor_unicode's BIDI_CLASS property (Q-6 coexistence). Fixes the digit-resolution divergence in one place instead of papering over it in the break engine.
5. **A1 + A3 + A4** on `AbstractString`. A1 and A3 need only `qor_unicode`, which `qor_text` already links — they can land in parallel with steps 1-4. A4 follows D-5.
6. **A14 (sentence segmentation)** inside `qor_textsegment`, alongside the carve rather than after it — the SB rule set belongs with the other UAX #29 machines.
7. **A2 (titlecase)** — **delivered 22 Dec 2026** (qor_text_plan_7): `ToTitle`/`ToTitle(locale)` via the exported `qor::TitleCaseMapping` driver, consuming the `qor_textsegment` UAX #29 WB machine and `FullCaseMapping`'s TITLE direction with whole-string context (Final_Sigma fidelity); retires the stale comment at `abstractstring.h`.
8. **A6 / A7 / A5** — **delivered 23 Dec 2026** (qor_text_plan_8a, qor_text_plan_8b): `Words()` and `BreakLines()` via the exported `qor::WordBreakPositions`/`LineBreakPositions`/`IsWordToken` drivers, and `Graphemes()` via the exported `qor::GraphemeBreakPositions` driver (`segmentation.h`), consuming the `qor_textsegment` UAX #29/#14/GCB machines. `Words()` filters to letter/digit-bearing tokens (A6-D1) and is **wrong for CJK until B1 lands** (documented in `abstractstring.md` + `segmentation.md`); width-aware line fitting deferred (A7-D1) — its A11 gate is lifted by the A8/A11 round below; `Graphemes()` returns every grapheme cluster with no filtering and is script-independent (A5-D1), cursor movement deferred (A5-D3), and the iterators' pointer-distance `distance` is left untouched (A5-D2, load-bearing per D165). **Item 8 complete.**
9. **B4** (conformance data) — **delivered 22 Dec 2026** (qor_text_plan_5, `f42548bb`): `NormalizationTest.txt` and `CollationTest_NON_IGNORABLE_SHORT.txt` are committed in `test/data` and consumed by the two conformance suites verifying A3/A4. It landed *with* A3/A4 rather than before them — the "do this before A4/A3" sequencing was inverted, harmlessly, since the data is exactly what verifies them. **Item 9 complete.**
10. **D** hygiene alongside whatever is touched; `segment/purpose.md` and `status.md` must change as part of the carve, not after.
11. **B1/B2/B3/B5/B6/B7** — resource-gated, schedule independently.

**Delivered after the numbered sequence** (the sequence above does not carry them): **A8 / A11** —
**delivered 23 Dec 2026** (qor_text_plan_9), the next Group A work, batched into one round:
`Script()`/`Direction()` (A8) and `EastAsianWidths()` (A11) via the exported
`qor::GuessTextProperties`/`qor::EastAsianWidths` drivers (`textproperties.h`) plus the
`east_asian_width_t` enum in `func.h`. This **lifts A7-D1's A11 gate**, and the follow-up
`DisplayWidth()` (A11-D3, cell-width model over the raw East_Asian_Width) **closes the A7
width-aware fitting gap** — the greedy fitting itself remains a separate future item — then records
the **`IsComplex()` exclusion** (shaping-internal; `qor_text` must not link `qor_textshaping`), and
keeps the `TS_script` / `qor::unicode::script` vocabulary consolidation deferred (§8).

---

## 8. Decisions

**Accepted 21 Dec 2026:**

- **D-1** Carve `segment/` out of `qor_textshaping` into a new **`qor_textsegment`** module (option 2). `qor_text` links `qor_textsegment`, not `qor_textshaping`.
- **D-2** Raise BIDI to a new **`qor_bidi`** module using `qor_textshaping` and `qor_unicode`.
- **D-3** Extract **`qor_codec`**, giving room to add the missing codecs without bloating `qor_text` sources.
- **D-4** Yes — **`qor_textsegment` includes sentence segmentation** (A14).
- **D-5** String-level normalization lives in **`qor_text`**, driving `qor_unicode`.
- **Q-1** **Ultra-narrow re-home.** Move `qor_textshaping`'s script types to `qor_unicode` **unmodified**, alongside script detection. Do *not* re-type onto `qor::unicode::script`. The ordinal `TS_script`, its DONT_KNOW/COUNT sentinels, `TS_script_tag` and the Cuneiform subdivision all survive verbatim, so no value space changes and no behaviour is at risk. Vocabulary *consolidation* is deferred until test data exists to validate it.
- **Q-2** **Bidi_Class belongs to `qor_textsegment`** — `qor_bidi` is raised above it and `qor_textsegment` lowered below, so the data lives in the lower module.
- **Q-3** **Yes**, the codepage registry moves to `qor_codec`; mop up callers that expect it from `qor_text`. Verified: no production caller outside `qor_text` exists (section 4/C4).
- **Q-4** Split `definitions.h` **by owner**, but only if the split is clean — a shared header beats duplication. Verified clean (section 4/C6): no shared header is needed, because `qor_textshaping` already links `qor_textsegment`.
- **Q-6** **Let the two bidi-class sources coexist.** `qor_textsegment` keeps the KBTS B2 table for breaking; `qor_bidi` reads qor_unicode's BIDI_CLASS for resolution. No behaviour change, no golden risk, reversible. Recorded as a known wart to revisit after `qor_bidi` is proven.
- **Q-7** **Script→direction lives in `qor_textsegment`**, beside `TS_direction`, which already depends on `qor_unicode` for the script type. A8's String-level detection API sits there.

**Deferred, with the reason recorded:**

- **Consolidating `TS_script` with `qor::unicode::script`.** The two vocabularies differ in 11 names (HAN/CJK_IDEOGRAPHIC, ORIYA/ODIA, JURC/JURCHEN, SIGNWRITING/SIGN_WRITING, CYPRIOT/CYPRIOT_SYLLABARY, COMMON+INHERITED+UNKNOWN vs DONT_KNOW+DEFAULT+DEFAULT2) and in structure: shaping subdivides Cuneiform into OLD_PERSIAN_CUNEIFORM / SUMERO_AKKADIAN_CUNEIFORM / UGARITIC_CUNEIFORM where qor_unicode has one CUNEIFORM. That subdivision is why E5 needed `TSScriptIdentities[178]` and `TSMapScriptIdentity` (`ucd/tables.cpp:5001,5183`) in the first place. Merging them is a value-space change across the engine, so it waits for test data that would show whether the consolidation is safe. **Consequence until then:** `qor_unicode` holds two script enums side by side, and `TS_ScriptTagToScript` stays a real lookup rather than becoming an identity cast.