---
Type: Plan
Title: "Collation"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Add the DUCET data file
    Status: Atomic
    Content:
  - Title: Generate the collation weight tables
    Status: Atomic
    Content:
  - Title: Add the collation API surface
    Status: Atomic
    Content:
  - Title: Implement the collation sort key and comparison
    Status: Atomic
    Content:
  - Title: Pin the collation sort key with tests
    Status: Atomic
    Content:
  - Title: Pin the collation comparison with tests
    Status: Atomic
    Content:
  - Title: Document the collation contract
    Status: Atomic
    Content:
---

## Goal

Add UCA collation - sort keys and comparison at Tertiary strength over the DUCET 18.0.0 root - the review's "no comparison or sort keys; case- and locale-aware comparison is a basic expectation." Case-awareness lands now (tertiary weights); locale-awareness arrives with the deferred CLDR tailoring.

## Resume

`Cursor: 7` - charted 17 Dec 2026 as the refinement of root item 4. All seven leaves executed 17 Dec 2026:

- Leaf 1 (Add the DUCET data file): `allkeys.txt` (UCA 18.0.0, 2.2M) fetched from `https://www.unicode.org/Public/UCA/latest/` and placed under `ucd/` with the correct header (allkeys-18.0.0.txt, Date: 2026-08-25, `@version 18.0.0`, `@implicitweights` lines present).
- Leaf 2 (Generate the collation weight tables): `build_collation` added to `tools/ucd-tables/gen_ucd_tables.py`; `ucdtables_gen.hh` regenerated with 39493 listed codepoints, 974 contractions (max length 3), 36162 distinct CE lists, 42148 CEs, 8 `@implicitweights` lines and 0 fourth weights; every prior count line unchanged and the `// doc:` line survives. Builder output verified row-by-row against `allkeys.txt` before the tables were trusted.
- Leaf 3 (Add the collation API surface): `collation.h` declares `CollationSortKey`/`CollationCompare`; `collation_weight_t` lands in `func.h` (not `ucdfunctions.h`) so the generated header, which includes `func.h`, stays self-contained; the CE-lookup declarations land in `ucdfunctions.h`.
- Leaf 4 (Implement the collation sort key and comparison): `collation.cpp` implements NFD (canonical decomposition + UAX #15 canonical ordering), the longest-contiguous-match CE mapping, Table 16 derived weights and the §7.3 key; `ucdfunctions.cpp` implements `collation_elements`, `collation_contraction` and `implicit_weight`.
- Leaves 5-6 (tests): `test/text/test_collation.cpp`, 13 cases, wired into `test/CMakeLists.txt`; `QORTest` `[OK](901/901)` exit 0.
- Leaf 7 (Document the collation contract): `collation.md` and `ucdfunctions.md`.

Two corrections to locked decisions, recorded with evidence per the CompatDecomposition precedent:

- **Buffer - `PODBuffer` is unreachable, not cycle-free.** The plan locked `qor::pipeline::PODBuffer<uint16_t>` on the claim that `qor_pipeline` does not reach `qor_unicode`. Linking it closes the cycle `qor_unicode -> qor_pipeline -> qor_error -> qor_text -> qor_unicode`: `src/qor/flyers/error` links `qor_text` and genuinely needs it (`error.h` includes the qor_text string headers), and `src/qor/essentials/text` links `qor_unicode`. CMake refuses the generate step for a cycle among shared libraries. The key is a `std::vector<uint16_t>` - the `FullCaseMapping` precedent - which also removes the `WriteRequest` silent-clamp sizing hazard and the ring-buffer read idiom.
- **Derived-weight placement.** Table 16 needs the `@implicitweights` ranges, `Unified_Ideograph` and block membership, all of which live in `ucdtables_gen.hh` and are reachable only from `ucdfunctions.cpp` under the one-TU rule. `implicit_weight` therefore exposes the lead unit and the base of the smallest range sharing that lead; the driver keeps the arithmetic, so the weights are still computed at runtime rather than baked into tables.

The plan is executed. Follow-ups recorded, not started: CLDR locale tailoring with the shifted/non-shifted Alternate and Quaternary weighting, proper Hangul collation (§10.1.6 tailoring methods), `AbstractString` wiring, merged sort keys (§1.6), and `CollationTest.zip` as optional conformance ground truth.

## Context

Inherited from the root `../plan.md`: the review (`docs/qor_unicode_review.md`) Missing functionality section with the user's verdicts; the seven "Yes" items; East_Asian_Width already wired (f8338873); the module state after the review fixes (HEAD 61cbfa0e) - virtual destructors, the honest `decompose_compatibility` stub, 79 properties (20 enumerated incl. `EAST_ASIAN_WIDTH`), `nfkc_case_fold`/`nfkc_simple_case_fold`, `compose`/`decompose` (dm1/dm2), `compose_hangul`/`decompose_hangul`, the four Quick-Check properties, `FULL_COMPOSITION_EXCLUSION`, `DEFAULT_IGNORABLE_CODE_POINT`; `QORTest` 878/878. Siblings: Normalization (root item 1), Compatibility decomposition (root item 2) and String-level case folding (root item 3) are refined, subtrees terminal.

Collation-specific state: no collation data in-tree (no UCA files under `ucd/`). The generator (`tools/ucd-tables/gen_ucd_tables.py`) emits dense packtab arrays plus sparse sorted-key tables (`ucd_nv_keys`/`ucd_nv_num`/`ucd_nv_den`, `ucd_sv_keys`/`ucd_sv_rows`, per-codepoint sequence ordinals over deduplicated flat arrays for `ucd_nfkc_cf`/`ucd_nfkc_scf`/`ucd_scx`) and reads the UCD version from `ucd/ReadMe.txt`. `ucdtables_gen.hh` is included by exactly one qor_unicode TU (`ucdfunctions.cpp`; the test TU also includes it for value counts) - `fullcase.cpp` consumes generated data only through `UCDFunctions` methods, never the header directly. `IUnicodeFunctions` is per-codepoint and all-pure-virtual, exported for external implementers - a new pure virtual would break them (the StringLevelCaseFolding decision); string-level drivers are free functions in qor_unicode (`FullCaseMapping`, `CaseFoldMapping` - `std::vector<codepoint_t>` in/out, appending).

Buffer dependency facts (verified 17 Dec 2026): the buffer toolkit (`qor::MutableBuffer`/`ConstBuffer`/`EncodedBuffer`, `src/qor/essentials/text/buffers/`) compiles into `qor_text` (`src/qor/essentials/text/CMakeLists.txt:21-22`), and `qor_text` links `qor_unicode` (`:32`) - so `qor_unicode` cannot link `qor_text` without a cycle, and `MutableBuffer`'s instantiated write paths reference qor_text's exports (`Reallocate` -> `Release` -> `BufferOverrunCheck` -> `BufferOverrunError`, `mutablebuffer.h:642,723-728`), so header-only use fails to link too. `qor::pipeline::PODBuffer<T>` (`src/framework/data/pipeline/podbuffer.h`) is a header-only template; its `Buffer` base out-of-line symbols compile into `qor_pipeline` (`src/framework/data/pipeline/CMakeLists.txt:4-5`), whose link set (`:15`) does not include `qor_unicode` - cycle-free. `QORTest` already links `qor_pipeline` on both platforms (`test/CMakeLists.txt:97,107`); `src/qor/essentials/text/unicode/CMakeLists.txt:16` links `qor_module qor_host qor_reporting qor_current`.

UCA data availability (verified 17 Dec 2026): UCA 18.0.0 has no versioned directory (the latest numbered release is 16.0.0); `https://www.unicode.org/Public/UCA/latest/` IS the official 18.0.0 release - its `ReadMe.txt` states "version 18.0.0 of UTS #10: Unicode Collation Algorithm" - shipping `allkeys.txt` (2.2M, header "allkeys-18.0.0.txt, Date: 2026-08-25"), `CollationTest.zip` (4.6M), `ctt.txt` (ISO/IEC 14651 Common Template Table - not a root input) and `decomps.txt` (DUCET-generation decompositions - not a root input). UTS #10 itself is version 18.0.0, revision 55, 2026-08-31 (Whistler/Scherer). The root's "DUCET pinned to UCA 18.0.0 (parallel to UCD 18.0.0)" is satisfiable from `latest/`.

## Decisions

Inherited from the root, linked not restated: D3, D8, D17, D78, D177, and the Collation scope locks (UCA root DUCET 18.0.0 now; Tertiary strength; sort keys; normalize-internal; CLDR tailoring deferred; Quaternary-with-CLDR-Alternate reminder); the root's Test and verification state (build/test commands) and its fault/hang/exception debugging bullet (Decisions) are inherited too. Locked here:

- **Variable weighting: Non-ignorable at Tertiary (UTS #10 §4 option 1 - "All mappings defined in the table are unchanged").** Rationale: the other options are special handling the root deferred. Shifted appends a fourth-level weight - a Quaternary feature the root's reminder defers to CLDR ("upgrade to Quaternary with CLDR-driven Alternate (shifted/non-shifted) handling"); Blanked is "equivalent to the Shifted option used with strength=tertiary" (§4 option 2) - i.e. shifted handling in disguise. So the root exposes DUCET weights unchanged at L1-L3: variable primaries (space, punctuation) sort by their listed weights ("a b" < "ab"), case differs at L3, accents at L2. The matching official conformance flavor is `CollationTest_NON_IGNORABLE.txt` (see Ground truth). The shifted/non-shifted Alternate parameter arrives with CLDR, per the root's reminder - recorded in the docs leaf so it survives.
- **Buffer correction (the root's toolkit-first wording):** the toolkit types compile into `qor_text`, which links `qor_unicode` - `qor_unicode` cannot use `MutableBuffer`/`ConstBuffer`/`EncodedBuffer` (link cycle; header-only use also fails because instantiated write paths reference qor_text's exports - evidence in Context). The decision's own fallback applies: **`qor::pipeline::PODBuffer<uint16_t>`** - header-only template, `Buffer` base symbols in `qor_pipeline`, cycle-free; `qor_unicode` adds `qor_pipeline` to its link set. `std::vector<uint16_t>` (the `FullCaseMapping` precedent) is rejected: the root locked the buffer toolkit for sort keys, and PODBuffer is reachable. Recorded as a correction to the root wording with evidence, per the CompatDecomposition Jamo-correction precedent. PODBuffer is a ring buffer: the driver resets it, writes via `WriteRequest`/`WriteAcknowledge` (capacity sized from the NFD length first - `WriteRequest` clamps silently, so sizing is a correctness point), and callers read via `GetItems`/`Reset` (idiom recorded in the docs leaf).
- **API shape:** free functions in qor::unicode, mirroring `FullCaseMapping`/`CaseFoldMapping` - `qor_pp_module_interface(QOR_UNICODE) void CollationSortKey(qor::pipeline::PODBuffer<uint16_t>& out, const std::vector<codepoint_t>& in);` and `qor_pp_module_interface(QOR_UNICODE) int CollationCompare(const std::vector<codepoint_t>& a, const std::vector<codepoint_t>& b);` returning <0/0/>0 (the §7.4 binary-comparison result). Not methods on `IUnicodeFunctions`: the interface is per-codepoint and exported for external implementers; a new pure virtual would break them. Input is `std::vector<codepoint_t>` (the `FullCaseMapping`/`CaseFoldMapping` precedent); the buffer decision covers the produced key, not the input. The driver RESETS `out` before writing (the key replaces contents - PODBuffer has no append-to-prefilled contract), unlike `FullCaseMapping`'s append. No strength parameter: Tertiary is fixed per the root; a strength parameter plus Alternate arrives with CLDR (recorded future extension, not silent). Naming: `CollationSortKey`/`CollationCompare` - explicit, PascalCase, parallel to the module's free functions; rejected: `SortKey`/`Compare` (generic, collides conceptually with the per-codepoint surface), `UCAKey` (acronym).
- **CE lookup placement (one-TU rule):** `ucdtables_gen.hh` stays included by exactly one qor_unicode TU (`ucdfunctions.cpp`). Collation data is exposed as NON-virtual `UCDFunctions` methods (declared in `ucdfunctions.h`, implemented in `ucdfunctions.cpp`): `struct collation_weight_t { uint16_t primary; uint16_t secondary; uint16_t tertiary; };`, `std::span<const collation_weight_t> collation_elements(codepoint_t cp) const` (the codepoint's DUCET CEs; empty span when unlisted - the driver derives), and `unsigned int collation_contraction(const codepoint_t* seq, unsigned int count, std::span<const collation_weight_t>* elements) const` (longest multi-codepoint DUCET entry match; 0 consumed when none). The driver consumes them through a `UCDFunctions` instance - the `fullcase.cpp` precedent. Derived-weight arithmetic (Table 16) lives in the driver, not in tables.
- **Key format (UTS #10 §7.3):** for each level L = 1..3: append a level separator **0000** before every level except the first (S3.2 normative, D37 - zero is guaranteed lower than any weight, so a prefix string sorts before its extension), then append each CE's L-th weight **if non-zero** (S3.3/S3.5, forward direction - root is not backwards-tailored). No trailing separator; no semi-stability tail (S3.10 out of scope - recorded boundary). Comparison is the binary comparison of the keys (§7.4).
- **Normalization (S1.1):** NFD is REQUIRED by UTS #10 §7.1 ("Convert the string into Normalization Form D") - the root's normalize-internal lock, applied as the spec prescribes: decompose each codepoint (recursive walk of the canonical dm tables + `decompose_hangul`), then canonically order the result per UAX #15 using the module's `combining_class` table. Internal to the collation driver - it does NOT depend on root item 1 (Normalization) landing; the canonical tables are already present. §9.5 (Avoiding Normalization) is a performance escape hatch, not needed for the first cut.
- **Table shape:** sparse sorted per-codepoint key array + per-codepoint CE-list ordinal over a deduplicated flat weight array (mirroring the `ucd_nfkc_cf` pattern); a separate contraction table for multi-codepoint DUCET entries (`<charList> ; <collElement>+` with charList > 1 - the root DUCET carries them, §6.1: canonical-equivalence preservation and Thai/Lao Logical_Order_Exception rearrangements); the generator reports parsed counts (listed codepoints, contractions, `@implicitweights` lines). Hangul syllables are absent from the DUCET (§10.1.6) - verify by grep at authoring time; they derive at runtime.
- **Derived weights (runtime, UTS #10 §10.1.3 Table 16):** unlisted codepoints map to two CEs `[.AAAA.0020.0002][.BBBB.0000.0000]`, BBBB always with bit 15 set; lead units FB00..FB05 (Tangut, Tangut Components, Nushu, Khitan Small Script, Jurchen, Seal - the `@implicitweights` lines), Han core `0xFB40+(CP>>15)`, Han other `0xFB80+(CP>>15)`, unassigned other `0xFBC0+(CP>>15)`, BBBB `(CP & 0x7FFF) | 0x8000` per row. The spec's own example U+4E00 -> `[.FB40.0020.0002][.CE00.0000.0000]` is citable ground truth. Constants are UCA-version-pinned; re-verify on upgrade (flagged, not a dependency).
- **Hangul:** not table-listed in the DUCET and no single standardized root method (§10.1.6 - implementations choose among Simple/Data/Terminator/Interleaving tailoring methods). The root gives Hangul syllables derived implicit weights (codepoint order within the implicit range); proper Hangul collation is a recorded follow-up alongside CLDR tailoring.
- **Ground truth (D177):** `ucd/allkeys.txt` rows (in-tree after leaf 1) and UTS #10 v18.0.0 (rev 55) sections - cite rows/sections per assertion. `CollationTest.zip` (official conformance: `CollationTest_SHIFTED/NON_IGNORABLE` × full/SHORT) is NOT in-tree - like `NormalizationTest.txt`, an optional follow-up, not a dependency; caveat recorded: the official suite compares at the identical level (S3.10 semi-stability, out of scope here), so it only validates ordering up to tertiary differences; our locked flavor matches `CollationTest_NON_IGNORABLE.txt`.
- **Scope boundaries:** no locale/CLDR tailoring (deferred by the root); no strength parameter; no semi-stability/identical level; no merged sort keys (U+FFFE concatenation, §1.6 - recorded follow-up; U+FFFE's reserved primary 0200 enters the table like any entry); string-surface wiring (`AbstractString` collation methods, the `FullCaseMapping` precedent) is a recorded follow-up.
- Plan format: deep-planning tree per `docs/future/PLAN-FORMAT.md`.

## Add the DUCET data file

Units: `src/qor/essentials/text/unicode/ucd/allkeys.txt` (new).

- Fetch `https://www.unicode.org/Public/UCA/latest/allkeys.txt` - `latest/` is the official UCA 18.0.0 release (ReadMe.txt: "version 18.0.0 of UTS #10"; verified 17 Dec 2026; file header "allkeys-18.0.0.txt, Date: 2026-08-25"); place it under `ucd/` beside the UCD 18.0.0 files. The file's own header carries provenance (© 2026 Unicode, Inc.; terms of use) - do not rewrite it.
- Verify the shape at authoring time: `@version 18.0.0` line; `@implicitweights` lines present; entries of the form `<charList> ; <collElement>+` with `[<alt><w1>.<w2>.<w3>(.<w4>)?]` and `*` marking variable CEs (UTS #10 §12.1); Hangul syllables (AC00..D7A3) absent.
- Stop: the file is in-tree; its header and `@version` line read 18.0.0; `ucd/ReadMe.txt` is unchanged (it documents the UCD - the allkeys provenance lives in the file header and collation.md); no other ucd/ file touched.

## Generate the collation weight tables

Units: `tools/ucd-tables/gen_ucd_tables.py`, regenerated `src/qor/essentials/text/unicode/ucdtables_gen.hh`.

- Add a sibling builder (alongside `build_decomposition` etc.): parse `allkeys.txt` - the `@version` line (report it), `@implicitweights` lines (report ranges + lead units), and entries: charList (1+ codepoints) + CE list; `*` marks variable CEs; tolerate a fourth weight (future CLDR) while emitting three-level data.
- Emit: a sparse sorted per-codepoint key array + per-codepoint CE-list ordinal over a deduplicated flat weight array (mirroring `ucd_nfkc_cf`); a separate contraction table for multi-codepoint charLists (sorted keys + CE ordinals); report lines for the listed-codepoint count, contraction count and implicitweights lines. Hangul syllables stay absent (derived at runtime).
- Regenerate `ucdtables_gen.hh`; the `// doc:` line survives; every prior count line is unchanged vs a captured baseline.
- Stop: regeneration exits 0; the collation tables are emitted with their counts (exact from the generator); every prior count line unchanged; the `// doc:` line survives; doc-link check passes.

## Add the collation API surface

Units: `src/qor/essentials/text/unicode/collation.h` (new), `src/qor/essentials/text/unicode/ucdfunctions.h`, `docs/src/qor/essentials/text/unicode/collation.md` (new, disclosure), `docs/src/qor/essentials/text/unicode/ucdfunctions.md`.

- `collation.h`: `// doc: docs/src/qor/essentials/text/unicode/collation.md` line after the license header; include `src/framework/data/pipeline/podbuffer.h`, `<vector>` and `func.h` (codepoint_t); declare `CollationSortKey(qor::pipeline::PODBuffer<uint16_t>& out, const std::vector<codepoint_t>& in)` and `CollationCompare(const std::vector<codepoint_t>& a, const std::vector<codepoint_t>& b)` with comments of at most 2 lines pointing at collation.md (UCA sort key, Tertiary strength, DUCET 18.0.0).
- `ucdfunctions.h`: declare the non-virtual CE-lookup additions - `collation_weight_t`, `collation_elements`, `collation_contraction` (signatures in Decisions); declarations only, no data.
- `collation.md`: brief disclosure that UCA sort keys are being added; the full contract lands with the Document leaf. `ucdfunctions.md`: disclose the CE-lookup methods and the one-TU rule they preserve.
- Stop: `qor_unicode` builds; doc-link check passes (`-Paths` on both headers); no comment longer than 2 lines in the touched headers.

## Implement the collation sort key and comparison

Units: `src/qor/essentials/text/unicode/collation.cpp` (new), `src/qor/essentials/text/unicode/ucdfunctions.cpp`, `src/qor/essentials/text/unicode/CMakeLists.txt`.

- `CMakeLists.txt`: add `collation.cpp` to the target sources; add `qor_pipeline` to `target_link_libraries` (PODBuffer's `Buffer` base symbols; cycle-free - `qor_pipeline` does not link `qor_unicode`, `src/framework/data/pipeline/CMakeLists.txt:15`); reconfigure per D78.
- `ucdfunctions.cpp`: implement `collation_elements` (sparse key lookup -> flat CE array span; out-of-range cp -> empty span, no read outside the table) and `collation_contraction` (binary search over the sorted contraction keys; longest match; 0 consumed when none).
- `collation.cpp` - `CollationSortKey`: reset `out`; normalize-internal per UTS #10 §7.1 S1.1 - NFD via the recursive canonical-decomposition walk (`decompose` dm tables + `decompose_hangul`) then canonical ordering per UAX #15 (`combining_class`); per position, map per §7.2 - longest contiguous match first (contraction via `collation_contraction`, then single codepoint via `collation_elements`), synthesizing derived CEs per §10.1.3 Table 16 when unlisted (verify at authoring time whether any root entry needs the S2.1.1-S2.1.2 discontiguous extension - the root DUCET's contractions are contiguous literal entries); form the key per §7.3 - levels 1..3, non-zero weights, separator 0000 between levels; size `out` from the NFD length BEFORE writing (`WriteRequest` clamps silently - sizing is correctness, not optimization).
- `CollationCompare`: build both keys into local PODBuffers (sized from NFD length), binary-compare the uint16 elements per §7.4, return <0/0/>0.
- Totality: empty input -> empty key (length 0); every codepoint contributes at least one CE (derived when unlisted); out-of-range codepoints derive per Table 16's unassigned row with no out-of-range reads.
- Stop: `qor_unicode` builds; `QORTest` runs `[OK](n/n)` exit 0 (existing suite still green); spot-verified against allkeys.txt rows (cite - e.g. U+4E00 derived `[.FB40.0020.0002][.CE00.0000.0000]` per the spec's own example); no out-of-range table or buffer reads; no comment longer than 2 lines.

## Pin the collation sort key with tests

Units: `test/text/test_collation.cpp` (new), `test/CMakeLists.txt` (wire the new file beside `text/test_unicode_functions.cpp text/test_fullcase.cpp`, reconfigure per D78).

- Cases (10, citing their allkeys.txt rows): L1 base order (a < Z despite codepoint order - cite the 0061/005A rows); L2 accent (o vs ô); L3 case (role vs Role - the §7.4 example's 0002/0008 tertiary values plus the rows); canonical equivalence (U+00C5 vs U+0041 U+030A -> equal keys - cite both rows); non-ignorable variable weighting (space sorts by its listed variable primary - "a b" < "ab"; cite the space row); a contraction (pick a verified root contraction row - Thai Logical_Order_Exception or an Indic vowel-pair contraction per §6.1); exact key structure for a small input (separator 0000 between levels per §7.3 S3.2, plus the codepoint's row); derived weights (U+4E00 per the spec example; plus a truly unassigned codepoint); the empty input yields an empty key.
- Ground truth (D177): every asserted sequence and weight verified against `ucd/allkeys.txt` rows (cite) and UTS #10 v18.0.0 sections before the assertion is written. `CollationTest.zip` is optional and not in-tree (identical-level caveat recorded in the docs leaf) - not a dependency.
- Stop: `QORTest` runs `[OK](n/n)` exit 0 (record the new value); the CMakeLists is wired and reconfigured per D78; ground truth cited per case; every level (L1/L2/L3), derived weights, a contraction and the empty input are covered.

## Pin the collation comparison with tests

Units: `test/text/test_collation.cpp` (the same new file; wired by the sort-key leaf, no further CMake change).

- Cases (3, citing their allkeys.txt rows): `CollationCompare` less/equal/greater mirroring the sort-key cases - less and greater from the L1 base-order pair (a vs Z) and the L3 case pair (role vs Role, 0002/0008 tertiary values); equal from the canonical-equivalence pair (U+00C5 vs U+0041 U+030A). Each direction is verified against the DUCET weights before the assertion is written.
- Ground truth (D177): every asserted ordering verified against `ucd/allkeys.txt` rows (cite) and UTS #10 v18.0.0 sections before the assertion is written.
- Stop: `QORTest` runs `[OK](n/n)` exit 0 (record the new value); less/equal/greater are each covered; ground truth cited per case.

## Document the collation contract

Units: `docs/src/qor/essentials/text/unicode/collation.md`, `docs/src/qor/essentials/text/unicode/ucdfunctions.md`.

- Record in `collation.md`: the API shape and its `FullCaseMapping` parallel (free functions, not interface methods - external implementers); the UCA 18.0.0 pin (DUCET source URL, `latest/` = official 18.0.0, verified date); Tertiary strength and the key format (levels 1..3, separator 0000, §7.3/§7.4); the Non-ignorable variable-weighting choice with its rationale and the deferred CLDR Alternate (shifted/non-shifted) + Quaternary reminder; normalize-internal (NFD per S1.1 + canonical ordering, UAX #15); derived weights (Table 16, the U+4E00 example); Hangul deferral (§10.1.6 - derived weights now, tailoring methods recorded); contractions; the PODBuffer rationale (the recorded correction - toolkit unreachable from qor_unicode, cycle evidence, the ring-buffer WriteRequest/GetItems/Reset idiom and the sizing-before-write contract); and the scope boundaries (no locale/CLDR, no strength parameter, no semi-stability, no merged keys, string-surface wiring a follow-up, CollationTest.zip optional with its caveat).
- `ucdfunctions.md`: the non-virtual CE-lookup methods and why they are not on `IUnicodeFunctions`.
- Stop: doc-link check passes; the docs match the implementation and reference no removed symbols; the Quaternary/Alternate reminder survives in the docs; no comment longer than 2 lines leaks back into the headers.