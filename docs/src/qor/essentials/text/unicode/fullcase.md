# FullCaseMapping and CaseFoldMapping contract

`FullCaseMapping` implements the string-level full case mapping defined by
the core specification's "Default Case Algorithms" section (3.13): it combines
the full mappings of SpecialCasing.txt with the simple mappings of
UnicodeData.txt, applies locale tailoring, and evaluates casing contexts over
the original sequence. `CaseFoldMapping` implements the string-level case
folding defined by CaseFolding.txt: it is locale- and context-free, and the
mode parameter selects SIMPLE / FULL / TURKIC_SIMPLE / TURKIC_FULL folding.
`fullcase.h` declares both functions and `fullcase.cpp` defines them. They
consume the codepoint-level primitives of `IUnicodeFunctions`
(`special_casing`, `simple_case`, `property`, `combining_class`, `case_fold`)
through a `UCDFunctions` instance, so the generated tables remain the single
source of case data and the interface keeps taking no context descriptor.

## What it guarantees

- The mapped sequence is appended to `out`; callers clear `out` first when a
  fresh result is wanted. Every input codepoint contributes either one or more
  output codepoints or none: a candidate whose mapped sequence is empty removes
  the codepoint.
- Per codepoint, candidates from `special_casing` are filtered to the requested
  `case_direction_t`. A candidate applies when all of its condition tokens hold:
  a token containing `_` is a casing context, anything else is a BCP 47 language
  tag matched against the locale's primary subtag (case-insensitive, `-` and
  `_` equivalent). An empty locale is the root, so no language row matches but
  unconditional and language-insensitive rows (Final_Sigma) still apply.
- Among the applicable candidates the most specific wins (more condition
  tokens); a conditioned row therefore overrides the unconditional one (U+0130
  lowercases to `i` in tr, not `i` + dot above). Ties keep file order. A
  codepoint with no applicable candidate falls back to its simple mapping in
  the direction, or to itself when unmapped.
- Contexts are evaluated over the original input sequence, never the partially
  built result (SpecialCasing.txt header):
  - `Final_Sigma`: possessive scans - skip the maximal run of
    Case_Ignorable characters to the left; the character before it must be
    Cased. Skip the maximal run to the right; no Cased character may follow.
    The possessive order matters because the Cased and Case_Ignorable sets
    overlap (e.g. U+0345 COMBINING GREEK YPOGEGRAMMENI is both).
  - `After_Soft_Dotted` / `After_I` / `More_Above` / `Before_Dot`: the
    dot-above contexts reduce to the nearest neighbour whose canonical combining
    class is 0 (a starter) or 230 (Above) - scanned backward for
    After_Soft_Dotted (must be Soft_Dotted) and After_I (must be U+0049),
    forward for More_Above (must be CCC 230) and Before_Dot (must be U+0307).
  - A `Not_` prefix negates the context (Not_Before_Dot). An unknown context
    never satisfies, negated or not, so a candidate carrying one is rejected
    rather than misapplied; future UCD additions degrade to the simple mapping.
- The function is total over the input: empty input yields an empty result and
  every codepoint is accounted for. Context scans are bounded by the sequence.
- `FullCaseMapping` takes an optional `spans` parameter (default `nullptr`,
  which keeps the historical behaviour exactly). When given:
  - `spans` must be pre-sized/reserved to `in.size()`; the function pushes
    exactly one entry per input codepoint, so `spans->size() == in.size()`
    after the call.
  - `(*spans)[i]` is the index in `out` where `in[i]`'s mapped sequence begins;
    the mapped sequence is `out[(*spans)[i] .. (*spans)[i+1])` for
    `i + 1 < in.size()`, and `out[(*spans)[in.size()-1] .. out.size())` for the
    last entry.
  - A zero-length span is legal by contract: no UCD 18.0 mapping currently
    produces zero codepoints, but SpecialCasing empty fields exist (e.g.
    `0307; ; 0307; 0307; tr After_I` drops the dot when lowercasing in tr), so
    the contract must not assume 1:1. Callers that pick per codepoint (the
    titlecase driver) must handle empty spans.
  - Build note: the defaulted parameter changes the mangled name, so every
    translation unit including `fullcase.h` must be rebuilt after the change
    (regenerate `cmakebuild`; a stale build surfaces as LNK2019).
- Titlecase is supported by the direction enum and consumed by the string-level
  driver `qor::TitleCaseMapping` (qor_text_plan_7, A2), which pairs a whole-
  string TITLE pass with a whole-string LOWER pass over UAX #29 word
  boundaries. See `docs/src/qor/essentials/text/titlecase.md`.

## CaseFoldMapping

- `CaseFoldMapping` appends the folded sequence to `out`; callers clear `out`
  first when a fresh result is wanted. It consumes the per-codepoint `case_fold`
  primitive, which consults the four CaseFolding.txt status tables (common,
  full, simple, turkic) in the order prescribed by the mode.
- Case folding is locale- and context-free by design (UAX #42 section 4.2).
  The only locale-flavoured folding is the Turkic (tr/az) variant, which the
  UCD exposes as status T and `case_fold_mode_t` exposes as TURKIC_SIMPLE /
  TURKIC_FULL. The driver takes the mode parameter and no locale parameter.
- The driver hides the internal fold buffer: it folds each codepoint into a
  fixed stack buffer sized to the longest CaseFolding.txt full fold (3
  codepoints in UCD 18.0: U+0390 -> U+03B9 U+0308 U+0301), then appends the
  returned length. A buffer of 4 codepoints is provably safe for the current
  UCD; re-verify the maximum on a UCD upgrade.
- Totality: empty input yields an empty result; every input codepoint
  contributes one or more output codepoints (identity when unlisted);
  out-of-range codepoints fold per `case_fold`'s existing behaviour with no
  out-of-range table reads.
- Scope boundary: the driver is the unicode-module building block. The string
  surface is now wired: `AbstractString::CaseFolded`/`CaselessEquals` call it
  (qor_text_plan_5, A1). String-level NFKC/NFKD case folding
  (`nfkc_case_fold`/`nfkc_simple_case_fold`) remains out of scope; this driver
  wraps `case_fold` only.

## Current state

- Implemented against the UCD 18.0.0 tables. `AbstractString::ToUpper` /
  `ToLower` (root locale) and their `std::string_view` locale overloads call
  it, closing the D173 ASCII-only deferral. `test/text/test_utf8string.cpp`
  exercises the string surface: full mappings (ß -> SS, ligatures, dotted I),
  final sigma (including case-ignorant skipping and locale insensitivity),
  Turkic tr/az (Not_Before_Dot, After_I, dotted-i pairs, script subtags) and
  Lithuanian lt (More_Above, After_Soft_Dotted, unconditional rows).

## Assumptions

- The input is a decoded codepoint sequence in iteration order; context is
  positional (neighbours in the sequence), not grapheme-cluster aware.
- Locale tags are expected to be well-formed BCP 47; a malformed tag simply
  matches no language row (root behaviour) rather than throwing.
- Condition-token classification relies on the UCD spelling convention:
  context tags contain `_`, BCP 47 language IDs never do.