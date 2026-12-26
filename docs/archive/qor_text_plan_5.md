# Implementation plan — String-level case folding, collation and normalization (A1 + A3 + A4)

Source: `docs/qor_text_opportunities.md` §7 item 5, with decision **D-5** (§8/C3) and the two
recorded wiring follow-ups this item closes: `docs/src/qor/essentials/text/unicode/fullcase.md:73-78`
(case-fold wiring) and `.../unicode/collation.md:118-119` (collation wiring).
Date: 22 Dec 2026.
Predecessors: §7 items 1-4 delivered — `qor_codec` (`bed4ade0`), script vocabulary →
`qor_unicode` (`b9071464`, `qor_text_plan_2.md`), `qor_textsegment` carve (`5426ce08`,
`qor_text_plan_3.md`), `qor_bidi` (`ea424dec`, `qor_text_plan_4.md`). This item is
orthogonal to all four: A1/A3 need only `qor_unicode`, which `qor_text` already links, and A4
follows D-5 without touching any new module (§7 item 5: "they can land in parallel with steps
1-4"). It blocks none of §7 items 6-8 and is blocked by none.
Successor: §7 items 6-8 — A14 (sentence segmentation, in `qor_textsegment`), A2 (titlecase,
needs `qor_textsegment` word segmentation), A5/A6/A7 (grapheme iterator, `Words()`,
`BreakLines()`). None of those is touched here.

Line references below are the **current** tree (post item 4). Re-locate every symbol by name
during implementation; the ranges are orientation, not gospel.

---

## 1. Goal

Land three Group A String-level features on `AbstractString`, all driven by `qor_unicode`
(which `qor_text` already links — `text/CMakeLists.txt:30`):

- **A1** — string-level case folding and caseless comparison, mirroring the existing
  `CaseMapped`/`ToUpper`/`ToLower` pattern.
- **A3** — collation-aware String comparison and sorting, exposing the existing
  `CollationSortKey`/`CollationCompare`.
- **A4** — string-level Unicode normalization (NFC/NFD/NFKC/NFKD), driver in `qor_text`
  driving `qor_unicode`, per D-5.

This is **additive**: no code moves out of any module, no value-space changes, no new module,
no topology change. `qor_text` gains methods on `AbstractString` and one new driver TU. The
existing operators (`==`, `<`, …) keep their current byte/code-point basis — every new feature
is opt-in, so nothing downstream changes behaviour and the 34 goldens are untouched.

```
qor_text  <- qor_module qor_host qor_reporting qor_unicode qor_codec qor_textsegment   (unchanged)
```

## 2. What lands where (nothing moves)

| Feature | New `qor_text` surface | Backing in `qor_unicode` (already linked) | Closes |
|---|---|---|---|
| A1 case folding | `AbstractString::CaseFolded`, `CaselessEquals` | `CaseFoldMapping` (`unicode/fullcase.h:25`) | `fullcase.md:73-78` wiring follow-up |
| A3 collation | `AbstractString::CollationKey`, `CollationCompare` | `CollationSortKey`/`CollationCompare` (`unicode/collation.h:16,22`) | `collation.md:118-119` wiring follow-up |
| A4 normalization | `AbstractString::Normalize` + exported driver `NormalizeCodePoints` | `UCDFunctions` primitives (`unicode/ucdfunctions.h:12`, `func.h:89-131`) | §3 A4 gap; D-5 |

The per-codepoint primitives A4 needs are all public on `IUnicodeFunctions`/`UCDFunctions`:
`decompose` (`func.h:95`), `compose` (`:94`), `combining_class` (`:89`),
`decompose_compatibility` (`:96`), `property` (`:102`). `combining_class` returns the same
canonical-combining-class value the internal canonical-order walks read (`ucdfunctions.cpp:80-82`),
and `property(cp, FULL_COMPOSITION_EXCLUSION)` (`unicodeproperty.h:51`) is the exclusion check
`greedy_recompose` uses (`ucdfunctions.cpp:277`). No `qor_unicode` surface is extended.

## 3. A1 — case folding and caseless comparison

**Backing.** `qor::unicode::CaseFoldMapping(out, in, mode)` (`fullcase.h:25`) folds a codepoint
sequence per CaseFolding.txt; `case_fold_mode_t` is SIMPLE / FULL / TURKIC_SIMPLE / TURKIC_FULL
(`func.h:35-41`). It is locale- and context-free (UAX #42 §4.2); the only locale-flavoured
variant is the Turkic mode.

**Surface on `AbstractString`** (mirrors `CaseMapped`, `abstractstring.h:1049-1061`):

- Private helper `CaseFoldMapped(case_fold_mode_t mode)` — decode via `DecodedCodePoints`
  (`:1068`), call `CaseFoldMapping`, re-encode through `EncodeIntoOutput` (`:1151`). Identical
  shape to `CaseMapped` (`:1049`).
- `ImplT CaseFolded() const` — **FULL** mode, the default for caseless matching (handles the
  multi-codepoint folds ﬁ→fi, ß→ss). No locale parameter: folding is locale-free.
- `ImplT CaseFolded(qor::unicode::case_fold_mode_t mode) const` — mode overload for SIMPLE /
  TURKIC_*.
- `bool CaselessEquals(const OtherT& other) const` — template constrained the way
  `CodePointCompare`'s cross-encoding operators are (`:215`): `decltype(...GetCodec())`. Decode
  both sides to code points, fold both with FULL, compare the sequences. Works across encodings
  (each side decoded through its own codec), so it is the caseless analogue of the relational
  operators' cross-encoding path.

**Decisions.**
- **Caseless equality only — no case-insensitive ordering.** Case folding is not order-preserving
  (folds are many-to-one and not monotonic), so a caseless `<` is not well-defined. Ordering is
  collation's job (A3). The opportunities doc's "no case-insensitive `==`/`<`" is answered with
  `==` (via `CaselessEquals`) and the ordering half deliberately left to A3.
- **Operators unchanged.** `operator==` stays byte-based, the relational operators stay
  code-point-based (`abstractstring.md:84-94`). `CaselessEquals` is additive; nothing existing
  changes.
- **Link closure unchanged.** `ToUpper`/`ToLower` already call `FullCaseMapping` inline from
  `abstractstring.h`, so any consumer calling them already links `qor_unicode`. A1 adds no new
  link requirement and needs no export marker (it is header-inline like `CaseMapped`).

## 4. A3 — collation-aware comparison and sorting

**Backing.** `qor::unicode::CollationSortKey(out, in)` and `CollationCompare(a, b)`
(`collation.h:16,22`): UCA sort key at Tertiary strength over the DUCET 18.0.0 root, Non-
ignorable, with NFD applied internally before weighting (`collation.md:14-19,64-74`). Hangul
syllables take derived implicit weights and sort in code-point order within their range
(`collation.md:58-62`); proper Hangul/CLDR tailoring is B2/B3, out of scope. No strength or
locale parameter — Tertiary over the root is fixed (`collation.md:110-113`).

**Surface on `AbstractString`:**

- `std::vector<uint16_t> CollationKey() const` — decode to code points, call `CollationSortKey`.
  The key replaces `out`'s contents; empty input yields an empty key (`collation.md:20-21`).
- `int CollationCompare(const OtherT& other) const` — template over `GetCodec`-constrained types
  (as A1's `CaselessEquals`); decode both, call `CollationCompare`, return `<0 / 0 / >0`.
  Cross-encoding, since each side is decoded through its own codec.

**Decisions.**
- **Opt-in, operators unchanged.** `<`/`==` keep the code-point/byte basis; collation is reached
  only through `CollationKey`/`CollationCompare`. Callers sort with `CollationCompare` (or bucket
  by `CollationKey`). This is exactly the "parallel to how `FullCaseMapping` was wired" follow-up
  `collation.md:118-119` records.
- **No semi-stability / identical level.** Keys differing only below tertiary compare equal
  (`collation.md:114-115`) — recorded, not resolved here.
- **Link closure unchanged.** Same reasoning as A1: `qor_unicode` is already linked by anything
  using the string surface; header-inline, no export marker.

## 5. A4 — string-level normalization

**Public surface.** `ImplT Normalize(qor::unicode::normalization_form_t form) const` — decode to
code points, hand to the driver, re-encode. `normalization_form_t` is NFC/NFD/NFKC/NFKD
(`func.h:44-50`). Non-mutating, returns a new string, like `ToUpper`. (Name is adjustable; the
plan uses `Normalize` for verb-first consistency with `ToUpper`/`Transcode`.)

**Driver — an exported `qor_text` free function, in its own TU.**

```cpp
// src/qor/essentials/text/normalize.h
qor_pp_module_interface(QOR_TEXT) void NormalizeCodePoints(
    std::vector<uint32_t>& out,
    const std::vector<uint32_t>& in,
    qor::unicode::normalization_form_t form);
```

Defined in a new `src/qor/essentials/text/normalize.cpp`, added to `qor_text`'s sources
(`text/CMakeLists.txt:11-14`). `abstractstring.h` includes `normalize.h` and `Normalize` calls
the driver. Both new files carry `// doc: docs/src/qor/essentials/text/normalize.md` (the `.h`
and `.cpp` share the doc, per the `constbuffer.h`/`constbuffer.cpp` precedent).

**Why a dedicated header + TU, exported.** This mirrors `qor_unicode`'s per-feature
`fullcase.h/.cpp`, `collation.h/.cpp`, `decimal.h/.cpp` pattern, and `qor_text` already exports
free functions with `qor_pp_module_interface(QOR_TEXT)` (`buffers/constbuffer.h:14`,
`buffers/mutablebuffer.h:21-23`). The export is load-bearing for the **link closure**: `qor_error`
links `qor_text` but **not** `qor_unicode` (`src/qor/flyers/error/CMakeLists.txt`), and `qor_text`'s
link to `qor_unicode` is not propagated to consumers' link interface, so it does not reach
`qor_error`. An inline driver in `abstractstring.h` that constructed `UCDFunctions` would force
every consumer that calls `Normalize` to link `qor_unicode` directly — an LNK2019 trap for
`qor_error` and any sibling. Routing the driver through an exported `qor_text` function keeps the
requirement at `qor_text.lib` (every consumer already links it); `qor_text.dll` itself links
`qor_unicode`, so the driver's `UCDFunctions` calls resolve. **Do not inline the driver into
`abstractstring.h`.**

**Algorithm — a sequence-level mirror of the per-codepoint `normalize`.** The driver reproduces
the four forms' steps from `UCDFunctions::normalize` (`ucdfunctions.cpp:311-365`) over the whole
sequence, using the public primitives:

1. **Decompose each input code point** into `seq`:
   - NFD/NFC: recursive canonical decomposition (`decompose`, Hangul algorithmic —
     `ucdfunctions.cpp:138-186`), mirroring `canonical_decompose_recursive` (`:210-225`).
   - NFKD/NFKC: compatibility decomposition first (`decompose_compatibility`, `:188-205`), then
     recursive canonical decomposition of each part, mirroring `compat_canonical_decompose`
     (`:292-309`).
2. **Canonical-order the whole sequence** (UAX #15 §6.2) via `combining_class`, mirroring
   `canonical_order` (`:230-262`) — starters anchor, non-starters insert by combining class.
3. **NFC/NFKC only — greedy recomposition** across the sequence via `compose` (`:110-136`),
   skipping any result with `property(composed, FULL_COMPOSITION_EXCLUSION) != 0`, mirroring
   `greedy_recompose` (`:267-287`); then canonical-order again.

One `std::vector` for the whole sequence — **no per-codepoint allocation**, which is the D-5/C3
point (`ucdfunctions.cpp:311` allocates a vector per code point inside `normalize`).

**Why the sequence algorithm, not "normalize each code point and concatenate."** Per-codepoint
NFC concatenated is **not** string-level NFC: it never composes across code-point boundaries.
Example — `A` + U+0301 + U+0300: string-level NFC composes `A`+U+0301 → U+00C1 (Á), giving
Á + U+0300; per-codepoint NFC leaves `A U+0301 U+0300` untouched. The driver must therefore
compose across the sequence (step 3), which is what makes it a faithful UTS #15 string-level
normalizer. The per-codepoint `normalize` stays as-is (it is correct for its single-codepoint
scope and is tested at `test/text/test_unicode_functions.cpp:1934`); the driver is a separate
sequence-level consumer of the same primitives.

**Correctness argument.** The driver applies the already-tested per-codepoint steps to the whole
sequence; the external oracle is `NormalizationTest.txt` (§6). `codepoint_t` is `uint32_t`
(`unicode/codepoint.h:12`), so the `std::vector<uint32_t>` signature matches `DecodedCodePoints`
(`abstractstring.h:1068`) and `FullCaseMapping`'s `codepoint_t` vectors interchangeably.

## 6. B4 — conformance data (verification for A3/A4)

§7 item 9 puts the conformance-data download "early — cheap, and the only way to verify A3/A4
properly." It lands here because A3/A4 are what it verifies; this discharges §7 item 9's
download half for the normalization and collation suites.

- **NormalizationTest.txt** — fetch from the official UCD distribution
  (`https://www.unicode.org/Public/UCD/latest/ucd/NormalizationTest.txt`) into `test/data/`.
- **CollationTest.zip** — fetch from `https://www.unicode.org/Public/UCA/latest/` (confirmed
  present there alongside `allkeys.txt`, the same source `collation.md:78-80` records). Use the
  **`CollationTest_NON_IGNORABLE`** flavor — it matches the implementation's Non-ignorable
  weighting (`collation.md:120-124`). Caveat recorded: that suite compares at the identical
  level, so with semi-stability out of scope it validates ordering only up to tertiary
  differences.
- The zip is 4.6 MB. Decide at implementation whether to commit the zip or extract the
  NON_IGNORABLE flavor file(s); the repo already carries binary fixtures (12 TTFs, goldens),
  so either is acceptable — prefer the smaller extracted fixture if it stands alone cleanly.
- The conformance test locates the data via the existing `QOR_TEST_SHAPING_DATA_DIR` compile
  definition (`test/CMakeLists.txt:102`, which points at `test/data`), the mechanism the shaping
  tests already use (`test/text/test_shape_goldens.cpp:82`). No new definition needed.

## 7. Steps

Test-first per `codingConventions.md:81` (write the test, see RED, implement to GREEN; report
honestly when RED was not observed). Each step leaves the tree building; regenerate `cmakebuild`
after the `CMakeLists.txt` change (`techContext.md:22-24`) and build one target per command.

1. **B4 data + conformance harness (RED).** Download both suites into `test/data`. Add
   `test/text/test_normalize_conformance.cpp` (runs `NormalizationTest.txt` against
   `AbstractString::Normalize` for all four forms) and
   `test/text/test_collation_conformance.cpp` (runs the NON_IGNORABLE suite against
   `CollationCompare`). Register both in `test/CMakeLists.txt` (source list, `:89` area). RED —
   `Normalize`/`CollationCompare` do not exist yet.

2. **A4 driver + `Normalize` (GREEN for normalization).** Create `normalize.h`/`normalize.cpp`
   (§5); add `normalize.cpp` to `text/CMakeLists.txt` sources; regenerate `cmakebuild`. Add
   `Normalize` to `AbstractString` and include `normalize.h` in `abstractstring.h`. Hand-written
   cases in `test/text/test_utf8string.cpp` (NFD ù→u+combining, NFC compose across a boundary —
   the `A`+U+0301+U+0300 case from §5, NFKD ﬁ→f+i, NFKC, empty, idempotence) plus the
   `NormalizationTest.txt` conformance from step 1. Build `qor_text`, `QORTest`. GREEN.

3. **A1 case folding (GREEN).** Add `CaseFoldMapped`/`CaseFolded`/`CaselessEquals` to
   `AbstractString`. Cases in `test_utf8string.cpp`: full fold (ß→ss, ﬁ→fi), SIMPLE keeps ﬁ,
   Turkic mode (ı/İ), caseless equality across encodings (`UTF8String` vs `UCS2String`), empty.
   Build. GREEN.

4. **A3 collation (GREEN).** Add `CollationKey`/`CollationCompare` to `AbstractString`; include
   `collation.h` in `abstractstring.h`. Cases in `test_utf8string.cpp`: level-1 ordering (a before
   Z), accent at level 2, case at level 3, canonical equivalence (Å == A+ring), cross-encoding,
   empty key. Plus the `CollationTest_NON_IGNORABLE` conformance from step 1. Build. GREEN.

5. **Verify (§9).** Full build; `QORTest` green from its own build directory; goldens
   byte-identical; no DLL symbol collisions; link-closure check.

6. **Documentation (§8).**

## 8. Documentation

- `docs/src/qor/essentials/text/abstractstring.md` — add the three method groups and the driver
  contract; note the operators are unchanged and the features are opt-in. Read it before editing
  and update it in the same change (`codingConventions.md:42`).
- `docs/src/qor/essentials/text/normalize.md` — new contract doc for `normalize.h`/`normalize.cpp`:
  the sequence algorithm, the D-5 placement, the exported-function/link-closure rationale, and the
  boundary-composition correctness argument.
- `docs/src/qor/essentials/text/unicode/fullcase.md:73-78` and `.../collation.md:118-119` — mark
  the wiring follow-ups closed (the string surface now exists). Do not rewrite the contracts
  themselves; only retire the "out of scope / follow-up" notes that this item discharges.
- `src/qor/essentials/text/status.md` — note the A1/A3/A4 additions on the string surface.
- memory-bank (at implementation time): `systemPatterns.md` note that `qor_text` now exposes
  case-fold/collation/normalization on the string surface driven by `qor_unicode`; `now.md`
  session plan.

Per the comment conventions, read each doc before editing and update it in the same change; a doc
that contradicts the code is worse than none.

## 9. Verification

- Full build green: `qor_text`, `QORTest`, and the untouched `qor_unicode`/`qor_textsegment`/
  `qor_textshaping`/`qor_codec`/`qor_bidi`. Regenerate `cmakebuild` after the `CMakeLists.txt`
  source-list change.
- `QORTest` green from its own build directory: `[OK](n/n)`, exit 0 (tests address `test/data`
  via `QOR_TEST_SHAPING_DATA_DIR` — `techContext.md:26`).
- **Golden oracle byte-identical:** `test_shape_goldens` matches `test/data/goldens` byte-for-byte.
  The change is additive to `qor_text` only — shaping/segment/unicode are untouched — so any diff
  is a bug, not a re-baseline.
- `NormalizationTest.txt` passes for all four forms against `AbstractString::Normalize`.
- `CollationTest_NON_IGNORABLE` ordering matches up to tertiary (the recorded caveat applies).
- Idempotence and boundary-composition spot checks: `Normalize(NFC)` of an already-NFC string is
  identity; the §5 `A`+U+0301+U+0300 case yields Á+U+0300, not `A U+0301 U+0300`.
- No DLL symbol collisions: `NormalizeCodePoints` is the only new `qor_text` export; confirm no
  duplicate definitions across the DLLs.
- Acyclicity / link closure: `qor_text`'s link list is unchanged; confirm no consumer of
  `qor_text` needs `qor_unicode` beyond what it already links (the exported-driver design keeps
  the requirement at `qor_text.lib`).

## 10. Risks and notes

- **Additive and reversible.** No code moves, no operators change, no topology change. Deleting
  the new methods, `normalize.h`/`normalize.cpp` and the two conformance tests leaves the tree
  exactly as before.
- **The exported-driver choice is load-bearing.** It exists to keep `qor_error` (and any
  `qor_text`-only consumer) from needing `qor_unicode` at link time. Do not "simplify" it by
  inlining the driver into `abstractstring.h` — that reintroduces the LNK2019 trap.
- **Boundary composition is the correctness crux of A4.** The driver must compose across code-point
  boundaries (step 3); concatenating per-codepoint `normalize` results is wrong (§5). The
  `NormalizationTest.txt` suite is the guard.
- **The driver mirrors, it does not replace.** `UCDFunctions::normalize` stays for its
  single-codepoint scope; the driver is a sequence-level consumer of the same primitives. Do not
  refactor `ucdfunctions.cpp` as part of this item.
- **Caseless equality is FULL-fold by default; there is no caseless ordering.** Folding is not
  order-preserving; ordering is collation's job (A3). Turkic folding is available via the mode
  overload, not via `CaselessEquals`.
- **Collation is Tertiary/root/Non-ignorable, fixed.** No strength or locale parameter (B2); no
  semi-stability (keys differing below tertiary compare equal). Hangul sorts by derived implicit
  weights; proper Hangul/CLDR tailoring is B2/B3, out of scope.
- **A4 lives in `qor_text` per D-5.** Do not move the driver to `qor_unicode`; the decision is
  accepted and the rationale (C3: the gap is the missing driver, not the module boundary) stands.
- **B4 data size.** `CollationTest.zip` is 4.6 MB; prefer the extracted NON_IGNORABLE fixture if
  it stands alone cleanly, else commit the zip. Record provenance (source URL + date) next to the
  data, as `collation.md:78-80` does for `allkeys.txt`.
- **Do not touch titlecase.** The stale comment at `abstractstring.h:612-619` ("Titlecase is not
  exposed here: it needs UAX #29 word segmentation") is A2 — §7 item 7 — and stays until then.
  This item does not expose `ToTitle`.
- **Do not touch `qor::unicode::script` / the two script vocabularies.** Nothing here needs a
  script; they stay coexisting per Q-1.
- **Ordering.** Item 5 blocks none of §7 items 6-8 (A14/A2/A5-A7 consume `qor_textsegment`, not
  this surface) and is blocked by none. It can land now, in parallel with nothing else pending.