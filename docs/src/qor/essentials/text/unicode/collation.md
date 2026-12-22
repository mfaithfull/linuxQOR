# Collation contract

`CollationSortKey` and `CollationCompare` implement UCA collation - sort keys
and comparison - over the Unicode Collation Algorithm's default table (DUCET).
`collation.h` declares both functions and `collation.cpp` defines them. They
are free functions of the `qor::unicode` namespace, parallel to
`FullCaseMapping` and `CaseFoldMapping`, and consume the codepoint-level
collation primitives of `UCDFunctions` through an instance, so the generated
tables stay the single source of collation data and `IUnicodeFunctions` keeps
taking no collation surface.

## What it guarantees

- The sort key is the UCA sort key of the input at Tertiary strength over the
  DUCET 18.0.0 root: the level 1 weights of every collation element, a level
  separator, the level 2 weights, a level separator, then the level 3 weights
  (UTS #10 7.3). A weight is appended only when it is non-zero, and the
  separator is 0000, which is guaranteed lower than any weight, so a string
  that is a prefix of another sorts before its extension.
- The key replaces the contents of `out` rather than appending to them, unlike
  `FullCaseMapping`. An empty input yields an empty key.
- `CollationCompare` returns the result of the binary comparison of the two
  sort keys (UTS #10 7.4): less than zero, zero or greater than zero for
  `a < b`, `a == b` and `a > b`.
- The functions are total over the input: every codepoint contributes at least
  one collation element, and a codepoint outside the Unicode repertoire derives
  per the unassigned row with no out-of-range table reads.

## Normalisation

- NFD is applied internally to the whole input before mapping (UTS #10 7.1
  S1.1): each codepoint is canonically decomposed - a recursive walk of the
  canonical decomposition tables, with Hangul handled algorithmically - and the
  concatenated sequence is then canonically ordered per UAX #15 using the
  module's combining-class table. The driver does not depend on the
  Normalization item of the root plan landing; the canonical tables are already
  present.
- Because the input is decomposed first, decomposable characters never reach the
  weight derivation, which is what UTS #10 10.1.3 assumes.

## Collation elements

- Per position of the NFD sequence the longest contiguous DUCET match wins: a
  multi-codepoint contraction first, then the single-codepoint entry (UTS #10
  7.2 S2.1).
- The match is then extended discontiguously (UTS #10 7.2 S2.1.1-S2.1.3, D32):
  each following non-starter C is tested as S + C, and on a match S is replaced
  by S + C and C is removed. The root DUCET does require this - canonical
  ordering can separate a mark from a base character a contraction was defined
  for, so the Cyrillic `0438 0306` and Tibetan `0F71 0F72` contractions are
  reachable only through the discontiguous extension.
- Only a matching C is removed (S2.1.3). A non-starter that does not extend the
  match is left for a later S2.1 iteration, where the longest-match search
  restarts at it, so it can still form a contraction of its own. The
  non-starters a successful discontiguous match skips over form the gap and are
  emitted after the match's collation elements; that ordering is what keeps
  canonically equivalent inputs collating identically.
- The look-ahead terminates at the first starter, and at a non-starter in a
  blocked context (D34, D35). A blocker B between C1 and C2 blocks when
  ccc(B) = 0 or ccc(B) >= ccc(C2); C1 itself is not between C1 and C2, so a
  non-starter immediately following S has no intervening blocker and is
  unblocked. A starter mapping to a completely ignorable element - U+00AD,
  U+034F - still blocks, which is how such a sequence is kept sorting as
  separate characters. Because canonical order sorts the marks between C1 and
  C2 by ccc ascending, the one immediately ahead of C2 carries the highest
  intervening class, so one test decides the whole look-ahead.
- A codepoint the DUCET does not list derives two elements
  `[.AAAA.0020.0002][.BBBB.0000.0000]` per UTS #10 10.1.3 Table 16, with bit 15
  of BBBB always set so it is never zero. The `@implicitweights` ranges - the
  siniform ideographic scripts - take precedence, using the lead unit of their
  line plus the base of the smallest range sharing that lead; core Han (the CJK
  Unified Ideographs and CJK Compatibility Ideographs blocks) uses 0xFB40 plus
  the codepoint shifted right by 15, other unified ideographs 0xFB80, and
  everything else 0xFBC0. The specification's own example - U+4E00 deriving
  `[.FB40.0020.0002][.CE00.0000.0000]` - is the pinned ground truth. These
  constants are UCA-version-pinned and must be re-verified on an upgrade.
- Hangul syllables are absent from the DUCET and have no single standardised
  root method (UTS #10 10.1.6), so they take derived implicit weights and sort
  in codepoint order within their implicit range. Proper Hangul collation - the
  Simple, Data, Terminator and Interleaving tailoring methods - is a recorded
  follow-up alongside CLDR tailoring.

## Variable weighting

- Non-ignorable at Tertiary (UTS #10 4, option 1): every mapping defined in the
  table is used unchanged, so a variable codepoint such as the space keeps its
  listed primary weight and "a b" sorts before "ab". The `*` marker and any
  fourth weight are parsed by the generator but not emitted.
- The alternatives are special handling the root deferred: Shifted appends a
  fourth-level weight, a Quaternary feature, and Blanked is shifted handling in
  disguise. The shifted/non-shifted Alternate parameter and Quaternary
  weighting arrive with CLDR tailoring - a recorded future extension, not a
  silent omission.

## Data and provenance

- The DUCET is `ucd/allkeys.txt`, UCA 18.0.0, fetched from
  `https://www.unicode.org/Public/UCA/latest/` on 17 Dec 2026; `latest/` is the
  official 18.0.0 release, whose ReadMe.txt states "version 18.0.0 of UTS #10".
  The file header carries its own provenance and is not rewritten.
- `tools/ucd-tables/gen_ucd_tables.py` builds the collation tables from it: a
  sparse sorted per-codepoint key array plus a per-codepoint CE-list ordinal over
  a deduplicated flat weight array, and a separate contraction table for
  multi-codepoint entries. Hangul syllables stay absent and derive at runtime.
- `ucdtables_gen.hh` is included by exactly one qor_unicode translation unit, so
  the tables exist once; the collation surface reaches them only through the
  non-virtual `UCDFunctions` methods recorded in `ucdfunctions.md`.

## Buffer choice - a recorded correction

- The plan locked `qor::pipeline::PODBuffer<uint16_t>` for the key, on the
  evidence that `qor_unicode` cannot use the qor_text buffer toolkit
  (`MutableBuffer`, `ConstBuffer`, `EncodedBuffer`): those types compile into
  `qor_text`, which links `qor_unicode`, and their instantiated write paths
  reference qor_text's exports, so header-only use fails to link too.
- `PODBuffer` proved unreachable as well, and the evidence contradicts the
  plan's cycle-free claim. Linking `qor_pipeline` from `qor_unicode` closes the
  cycle `qor_unicode -> qor_pipeline -> qor_error -> qor_text -> qor_unicode`:
  `src/qor/flyers/error` links `qor_text` and genuinely needs it (`error.h`
  includes the qor_text string headers), and `src/qor/essentials/text` links
  `qor_unicode`. CMake refuses the generate step for a cycle among shared
  libraries, so the link is not available to this module at all.
- The fallback is therefore the `FullCaseMapping` precedent: the key is a
  `std::vector<uint16_t>`. This also removes the PODBuffer sizing hazard -
  `WriteRequest` clamps silently, so an undersized buffer would truncate a key
  without a signal - and the ring-buffer read idiom, since a vector is read
  contiguously from its start.

## Scope boundaries

- No locale-aware (CLDR) tailoring and no strength parameter: Tertiary over the
  root is fixed. Both arrive with CLDR.
- No semi-stability or identical level (UTS #10 3.10), so keys that differ only
  below tertiary compare equal.
- No merged sort keys (U+FFFE concatenation, UTS #10 1.6); U+FFFE's reserved
  primary enters the table like any entry.
- The collation surface is wired onto `AbstractString` (`CollationKey`/
  `CollationCompare`, qor_text_plan_5 A3), parallel to how `FullCaseMapping`
  was wired.
- The official conformance suite is in-tree as
  `test/data/CollationTest_NON_IGNORABLE_SHORT.txt`, extracted from
  `https://www.unicode.org/Public/UCA/latest/CollationTest.zip` on 22 Dec 2026;
  the SHORT flavour carries the same 212036 sequences as the full file with the
  informational comments omitted (UTS #10 12.2). Caveat recorded - the suite
  compares at the identical level, so with semi-stability out of scope it
  validates ordering only up to tertiary differences. Lines carrying surrogate
  codepoints are filtered, which the suite permits for implementations that do
  not weight surrogates as reserved codepoints.

## Assumptions

- The input is a decoded codepoint sequence in iteration order.
- The DUCET and the derived-weight constants are pinned to the same UCA version.