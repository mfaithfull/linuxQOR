# FullCaseMapping contract

`FullCaseMapping` implements the string-level full case mapping defined by
the core specification's "Default Case Algorithms" section (3.13): it combines
the full mappings of SpecialCasing.txt with the simple mappings of
UnicodeData.txt, applies locale tailoring, and evaluates casing contexts over
the original sequence. `fullcase.h` declares the function and `fullcase.cpp`
defines it. It consumes the codepoint-level primitives of `IUnicodeFunctions`
(`special_casing`, `simple_case`, `property`, `combining_class`) through a
`UCDFunctions` instance, so the generated tables remain the single source of
case data and the interface keeps taking no context descriptor.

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
- Titlecase is supported by the direction enum but not exposed on the string
  surface (`AbstractString::ToUpper`/`ToLower`): word-level titlecasing needs
  UAX #29 segmentation, which is out of scope.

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