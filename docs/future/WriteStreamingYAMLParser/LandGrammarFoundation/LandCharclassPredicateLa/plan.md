---
Type: Plan
Title: "Land the charclass predicate layer"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: Write the charclass pair
    Status: Atomic
    Content:
  - Title: Wire charclass and run the gates
    Status: Atomic
    Content:
---

# Land the charclass predicate layer

Slug: `LandCharclassPredicateLa` - from "Land the charclass predicate layer" (`the` dropped, PascalCased, 27 chars, capped at 24: tail `yer` dropped). Siblings in `../plan.md`: indent/line-break, separator/comment, directives, tag handles/prefixes, properties/anchors.

## Goal

Land `parser/charclass.{h,cpp}` - all 62 section-5 productions as named static predicates - dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1) and `../../plan.md` (root D10): every section-5 production becomes `static bool <production_name_underscored>(uint32_t cp)`, table-driven range sets, no duplicated literals, no inlined character tests in state classes. Grammar pinned: section 5 = `test/data/yaml_grammar.md` lines 26-392 - Read ONLY that range. Tolerances: root D16 (`.h`/`.cpp` pair = one artifact; build + gates = one action), D14 (chunked writes: Write part 1 + Edit-append on the part-1 tail), D11 (build output grepped, never dumped).

## Write the charclass pair

Atomic: one artifact pair `src/components/protocols/yaml/parser/charclass.{h,cpp}` (chunked per D14 if over ~400 lines).

Enumerate all 62 productions from grammar lines 26-392 while writing; includes the parameterized families sharing predicates where character sets are identical (`ns-dec-digit`, `nb-ascii-printable`, `c-printable`, `nb-json`, `c-byte-order-mark`, `ns-char`, `ns-ascii-char`, `ns-non-special-char`, `nb-json-*`, `s-space`, `s-tab`, `b-line`, `b-cr`, `b-lf`, `b-ns-char`, `ns-uri-char`, `ns-h-char`, `c-ws` families, `nb-*`, `ns-*` printable sets). Names exactly after the productions (dashes -> underscores).

Stop condition: header grep counts 62 predicates; pair carries definitions; nothing else touched.

## Wire charclass and run the gates

Atomic: one gate action (root D16): CMake `add_library` line for `parser/charclass.cpp` in the yaml module, build, gates.

`cmake --build cmakebuild --target QORTestJSON QORTestYAML --config Debug`; grep `"\\): error|fatal error|Build FAILED"`; run `.\QORTestYAML.exe` from `cmakebuild\test\components\protocols\yaml\Debug` and `.\QORTestJSON.exe` from its Debug dir (raised timeout).

Stop condition: grep empty, `Covered: 40/40` unchanged, JSON exit 0 - the layer is inert.
