# Review of qor_unicode 17/12/2026

## Correctness

decompose_compatibility is a stub returning 0 for every codepoint (ucdfunctions.cpp:135). Confidently wrong for the ~700 codepoints that do have compatibility decompositions (U+FB01 ﬁ→f+i, U+2166 Ⅶ→VII). It blocks NFKD, and the API cannot distinguish "none" from "not implemented".
Raw East_Asian_Width is unreachable. unicode_property_t has no EAST_ASIAN_WIDTH entry; the only access is eastasian_width(), which folds the property into a cell count. Ambiguous (A) reports 1 cell but is 2 in CJK contexts; Halfwidth (H) reports 1. Callers cannot recover the property.
Doc/code contradictions (conventions: a contradicting doc is worse than none):
func.md:17-19 claims the pure virtuals are private; they are public (func.h:86).
ucdfunctions.md:131 says superseded ucdtable.h "remains in the tree"; it does not exist.
ucdfunctions.md:32 typo decompose_compatability.
ucdtables_gen.hh:3 links ucdtables_gen.md, which does not exist — the generated file's contract is unrecorded.
is_default_ignorable (func.h:303) hardcodes the Unicode 14.0 list. It still matches UCD 18.0's DerivedCoreProperties.txt exactly, but it duplicates the generated DEFAULT_IGNORABLE_CODE_POINT property and will drift silently on the next upgrade.
No virtual destructor on IUnicodeFunctions or UCDFunctions. Harmless today (stack instances only), but the interface is exported for other modules to implement, so polymorphic deletion is a latent trap.
func.h:176 has a commented-out //qb::object_header_t header;.

## Convention compliance

Comment discipline is the largest deviation. The rules cap comments at 2 lines and push everything longer into docs/src/. Violations: func.h:264-301 (38-line Default_Ignorable block), func.h:28-82, fullcase.h:15-43 (30 lines), fullcase.cpp (many 3-6 line blocks), combiningclass.h:90-172 (~80 lines), unicodeproperty.h:10-16.

## Missing tests

The 19 cases cover the codepoint-level API well. Gaps, in priority order:

FullCaseMapping has zero tests. It backs AbstractString::ToUpper/ToLower (abstractstring.h:1053) and is the most complex new code in the change set. Untested: Final_Sigma, After_I, More_Above, After_Soft_Dotted, Not_Before_Dot, the lt/tr/az rows, the empty-mapped removal case, the most-specific-wins tie-break, and the simple-case fallback.
decompose_compatibility untested — which is why the stub went unnoticed.
Out-of-range codepoints (0x110000, 0xFFFFFFFE, 0xFFFFFFFF) untested for every accessor; the doc claims totality but nothing pins it.
general_category for UNASSIGNED / SURROGATE / PRIVATE_USE / FORMAT.
eastasian_width for Na, A, H — only W/F/1 are pinned, so the ordinal mapping could regress silently.
mirroring for non-BMP pairs and self-mirroring codepoints.
compose/decompose: no 64-bit-table path (base ≥ U+0800), no three-part Hangul LVT, no CompositionExclusions case.
property: ~12 of 78 properties touched; 19 enumerated properties have no name-resolution coverage.
numeric_value: no 10^12 magnitudes, no Roman numerals.
No round-trip test that property_value_name covers every enumerated property's full value set.


## Missing functionality

> **Superseded 21 Dec 2026.** This list predates the completion of shaping Steps E,
> F and G. Several entries below are now provided by `qor_textshaping` segmentation
> (grapheme, word, line) or by `qor_unicode` string-level case/collation, and the
> titlecase entry's stated blocker no longer exists. The current, reconciled map of
> every gap and what blocks it is `docs/qor_text_opportunities.md`. Kept below as the
> historical record.

Note (20 Dec 2026): per the segmentation-ownership decision
(`src/qor/essentials/text/Shaping_StepE_design.md` section 5.5), qor_textshaping
owns segmentation entirely. The UAX #29/#9 segmenter entries below (grapheme
clustering, word segmentation, line breaking, bidi resolution) are permanently
out of scope for qor_unicode — "(Defer)" for those entries means "boundary",
not "TODO".

String-level case folding — FullCaseMapping covers UPPER/LOWER/TITLE only; no sequence driver for case_fold with locale/context. (Yes. Add this)

-UAX #29 group-
String-level titlecasing — acknowledged in D177 as needing UAX #29. (Defer)

Grapheme clustering (UAX #29) — GCB/Grapheme_Base/Grapheme_Extend exposed as properties, no segmenter. Needed for iteration, cursor movement, and titlecase. (Defer)

Word segmentation (UAX #29) — Word_Break exposed, no algorithm. (Defer)

Line breaking (UAX #14) — LineBreak exposed, no rules. (Defer)

Bidirectional algorithm (UAX #9) — Bidi_Class, mirroring, Bidi_Control present as data, no resolution. (Defer)

Block enumeration / name→range reverse lookup. (Defer)

Variation sequence application — standardized_variant returns a description and environments but no way to resolve or apply a variant. (Defer - needs shaping)

Character name lookup — only property value names; no UnicodeData.txt field 1. (Defer unless required by others being implemented)
