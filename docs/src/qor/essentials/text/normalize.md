# NormalizeCodePoints contract

`NormalizeCodePoints` normalizes a whole codepoint sequence to one of the four
Unicode normalization forms - NFC, NFD, NFKC, NFKD (UAX #15). It is an exported
`qor_text` free function: declared in `normalize.h`, defined in `normalize.cpp`,
reached from the string surface through `AbstractString::Normalize`. It drives
the per-codepoint primitives of `qor::unicode::UCDFunctions` (`decompose`,
`compose`, `combining_class`, `decompose_compatibility`, `property`); no
`qor_unicode` surface is extended for it.

## What it guarantees

- The result is the sequence-level normal form of the input. Decomposition is
  applied per codepoint, canonical ordering is applied to the whole sequence,
  and for NFC/NFKC recomposition runs across the whole sequence. The result is
  assigned into `out`, which replaces its contents, so a fresh result needs no
  caller clearing.
- The function is total over the input: empty input yields an empty result, and
  every input codepoint contributes at least one output codepoint.
- Each form is idempotent: normalizing an already-normalized sequence returns
  it unchanged.
- One sequence vector backs the whole operation. There is no per-codepoint
  allocation inside the driver - the point of D-5/C3. `UCDFunctions::normalize`
  allocates a vector per codepoint, which is acceptable for its
  single-codepoint scope but not for a string driver.

## Algorithm

The driver mirrors the per-codepoint steps of `UCDFunctions::normalize` over the
whole sequence:

1. Decompose each input codepoint. NFC/NFD take the recursive canonical
   decomposition (`decompose`, with Hangul handled algorithmically). NFKC/NFKD
   take the compatibility decomposition first (`decompose_compatibility`), then
   the recursive canonical decomposition of each part, so a canonical
   decomposition whose parts carry compatibility mappings expands fully.
2. Canonical-order the whole sequence (UAX #15 6.2) via `combining_class`:
   starters anchor, non-starters insert by combining class.
3. NFC/NFKC only - greedy recomposition across the sequence via `compose`,
   skipping any result whose `property(..., FULL_COMPOSITION_EXCLUSION)` is
   set, then canonical-order again.

The driver mirrors, it does not replace: `UCDFunctions::normalize` stays for its
single-codepoint scope and the driver is a separate sequence-level consumer of
the same primitives.

## Boundary composition - the correctness crux

Per-codepoint NFC concatenated is **not** string-level NFC: it never composes
across codepoint boundaries. `A` + U+0301 + U+0300 normalizes under string-level
NFC to U+00C1 + U+0300 - the base composes with the first mark across the
boundary, and the second mark cannot compose and stays - while per-codepoint NFC
leaves all three codepoints untouched. The driver therefore composes across the
sequence (step 3), which is what makes it a faithful UTS #15 string-level
normalizer. The guard is the official suite: `NormalizationTest.txt` runs against
`AbstractString::Normalize` for all four forms in
`test/text/test_normalize_conformance.cpp`.

The greedy recomposition preserves canonical equivalence. An offer to compose is
refused when an intervening mark's combining class is not below the candidate's,
because composing would reorder the marks and break canonical equivalence; a mark
that cannot compose is pushed without moving the starter, so a starter is not
blocked from composing with a later mark; and a starter that cannot compose opens
a new group, so Hangul jamo - all of combining class zero - still compose.

## Placement and linkage - D-5

The driver lives in `qor_text`, not `qor_unicode` (D-5, qor_text_opportunities
section 8 / C3): the gap was the missing driver, not the module boundary.
`qor_unicode` keeps the per-codepoint `normalize`.

The export is load-bearing for the link closure, not decoration. `qor_error`
links `qor_text` but **not** `qor_unicode`, and `qor_text`'s link to
`qor_unicode` is not propagated to consumers' link interface, so it does not
reach `qor_error`. An inline driver in `abstractstring.h` that constructed
`UCDFunctions` would force every consumer calling `Normalize` to link
`qor_unicode` directly - an LNK2019 trap for `qor_error` and any sibling.
Routing the driver through an exported `qor_text` function keeps the requirement
at `qor_text.lib`, which every consumer already links; `qor_text.dll` itself
links `qor_unicode`, so the driver's `UCDFunctions` calls resolve. Do not inline
the driver into `abstractstring.h`.

## Assumptions

- The input is a decoded codepoint sequence in iteration order. `codepoint_t` is
  `uint32_t`, so the signature matches `DecodedCodePoints` and the full-case
  drivers interchangeably.
- The caller wants a fresh result: `out` is replaced, not appended to.
- The UCD tables are pinned to 18.0.0; re-verify the forms on a UCD upgrade.