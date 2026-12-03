---
Type: Plan
Title: "Build the qor_sgml library"
Parent:
Level: 0
Cursor: 7
Items:
  - Title: Define the concrete-syntax config model
    Status: Done
    Content: ./DefineConcreteSyntaxConf/plan.md
  - Title: Build the mode-driven scanner
    Status: Done
    Content: ./BuildModeDrivenScanner/plan.md
  - Title: Reach the XML profile milestone
    Status: Done
    Content: ./ReachXmlProfileMilestone/plan.md
  - Title: Build the entity resolver
    Status: Done
    Content: ./BuildEntityResolver/plan.md
  - Title: Build the DTD parser
    Status: Done
    Content: ./BuildDtdParser/plan.md
  - Title: Build the structure builder and validator
    Status: Done
    Content: ./BuildStructureBuilderAnd/plan.md
  - Title: Build the emitter
    Status: Done
    Content: ./BuildEmitter/plan.md
---

## Goal

A qor_sgml library that parses and generates SGML (ISO 8879:1986) as a configurable markup kernel, with XML and HTML as fixed profiles of the same engine.

## Resume

Cursor 7 - item 7 (Build the emitter) executed: `emit/emitoptions.h` (minimization level, escaping preference, quote override, XML-declaration and raw-span flags), `emit/escape.h` (delimiter/shun-aware escaping with entity/charref/CDATA choices), `emit/emitter.h` (Document -> `std::string` under the ConcreteSyntax, declared content as marked sections, config-driven delimiters), `emit/minimize.h` (SHORTTAG empty tags, OMITTAG omissions and net-enabling tags per the Dtd's [122]-[124] specs), `sgml.h` inline `emit()` entry point, and `emit_tests.cpp` round-trip golden tests under XML_PROFILE/SGMLREF/HTML_PROFILE. During verification `Utf8FromU32` was deduplicated between `emit/escape.h` and `entities/external.h`, and `entities/contentexpand.h` `ResolveCharacterCode` was relaxed to accept function-character codes so numeric charrefs (`&#38;`) resolve. QORTestSGML exits 0 with 91/91 tests passing. The root tree is terminal: all seven items Done.

## Context

Grammar source of truth: `test/data/sgml_grammar.md` (203 productions [1]-[203], figures 1-8, semantic constraints, revised-clause-12 appendix). Family context: `docs/sgml_languages.md` (SGML -> XML -> XHTML). Design conversation of 1 Dec 2026 produced the layered decomposition below; the user endorsed the layered approach and the de-risked build order (XML profile first).

```mermaid
flowchart TD
    DECL[SGML Declaration Parser] --> CFG[Concrete Syntax Config]
    CFG --> SCAN[Mode-Driven Scanner]
    SCAN --> TOK[Token Stream]
    TOK --> PROLOG[Prolog/DTD Parser]
    PROLOG --> DTD[DTD Model]
    TOK --> STRUCT[Structure Builder + Tag Inference]
    DTD --> STRUCT
    DTD --> ENT[Entity Resolver]
    ENT --> SCAN
    STRUCT --> TREE[Document Tree]
    DTD --> VAL[Content-Model Validator]
    TREE --> VAL
    TREE --> EMIT[Emitter / Generator]
    CFG --> EMIT
```

## Decisions

- [D79](../../agent/DECISIONS.md): one configurable markup kernel; XML/HTML are profiles, not separate parsers
- [D80](../../agent/DECISIONS.md): scanner is a mode-driven automaton built from the config, emitting structured tokens
- [D81](../../agent/DECISIONS.md): entity expansion is lexical; content-level splices into the scanner, parameter entities feed the DTD parser
- [D82](../../agent/DECISIONS.md): DTD parser shared with XML via feature gates; prolog is a separate phase
- [D83](../../agent/DECISIONS.md): tag inference is a pluggable module reused for HTML; well-formedness separated from validation
- [D84](../../agent/DECISIONS.md): emitter driven by the same config; parse -> model -> emit
- [D85](../../agent/DECISIONS.md): clause 12 link processing is out of scope for this effort
- [D86](../../agent/DECISIONS.md): qor_sgml code lives under `src/components/data/formats/sgml/` following the qor_jsondata component pattern; tests under `test/components/formats/sgml/`
- Local: input bytes are decoded to code points by the existing `qor_unicodetextfilter` (`src/components/data/pipeline/filters/unicodetextfilter`) in the input pipeline before the scanner; config class tables are keyed by code point, DESCSET covers 0-127, and the profile constants extend the tables for higher code points (XML: >=128 is DATACHAR, names stay ASCII).
- Local: `XML_PROFILE` quantities/capacities are `INT32_MAX`; `HTML_PROFILE` (SGMLREF syntax, NAMECASE GENERAL YES, SHORTTAG+OMITTAG on) is defined in the config node even though no milestone consumes it yet; the SGML declaration parser [171]-[199] stays deferred, owned by no root item.
- Local: the scanner's token interface is a pull iterator - the consumer drives it; that is what makes the prolog-complete-before-content ordering (D82) and the resolver's source-stack splicing work.
- Local: each milestone's golden-test item adds its `*_tests.cpp` to the `QORTestSGML` sources in `test/components/formats/sgml/CMakeLists.txt`.

## Define the concrete-syntax config model

L0. The SGML declaration ([171]-[199]) is data: character classes (figures 1-2), general + shortref delimiter sets (figures 3-4), naming rules, quantities/capacities (figures 5-6), feature flags (SHORTTAG, OMITTAG, DATATAG, RANK, NAMECASE, CONCUR, SUBDOC, FORMAL). Define the config object every other layer reads, plus the built-in XML and HTML profile constants and the reference concrete syntax (figure 7) as the golden test config. Refined: [DefineConcreteSyntaxConf/plan.md](./DefineConcreteSyntaxConf/plan.md).

## Build the mode-driven scanner

L1. A pushdown automaton whose states are the recognition modes of figure 3 (TAG/MD/PI/REF/GRP/LIT/DS/CXT) plus the contextual constraints (GI, ELEM, MSE, CREF). The delimiter trie is built from the config. Emits structured tokens (TagOpen(GI, attrs), Text, Ref, DeclOpen, ...), not raw character soup, because attribute-value normalization is config-dependent. Refined: [BuildModeDrivenScanner/plan.md](./BuildModeDrivenScanner/plan.md).

## Reach the XML profile milestone

The de-risking gate: config + scanner + a plain well-formedness stack parse an XML document to a tree with the fixed XML config. This proves the kernel end-to-end before any SGML-only feature exists, and gives a useful, testable XML parser early. Refined: [ReachXmlProfileMilestone/plan.md](./ReachXmlProfileMilestone/plan.md).

## Build the entity resolver

L2. Two interfaces: content-level expansion (general entities, character references, shortrefs, SDATA/CDATA) that splices back into the scanner input - entity expansion in SGML is lexical - and declaration-level expansion (parameter entities in ps/ts/ds) that feeds the DTD parser. XML reuses only the predefined-entity + charref subset. Refined: [BuildEntityResolver/plan.md](./BuildEntityResolver/plan.md).

## Build the DTD parser

L3. Parses ELEMENT/ATTLIST/ENTITY/NOTATION (and SHORTREF/USEMAP for SGML) into a DTD model: content-model trees, attribute tables, entity tables. XML's DTD is a strict subset (no SHORTREF, LINKTYPE, data tags, ranked names, NUTOKEN) - same parser, feature-gated. The prolog is a separate phase: SGML content cannot be parsed before the DTD is complete. Refined: [BuildDtdParser/plan.md](./BuildDtdParser/plan.md).

## Build the structure builder and validator

L4+L5. Stack-based tree construction; the SGML-specific tag-inference module (OMITTAG implicit start/end tags from content models, net-enabling tags, empty tags) is pluggable and is exactly what an HTML parser needs. Validator: content-model matching (model groups as regexes with and/or/seq + occurrence indicators, exclusions/inclusions). Well-formedness stays separate from validity. Refined: [BuildStructureBuilderAnd/plan.md](./BuildStructureBuilderAnd/plan.md).

## Build the emitter

L6. Mirror of the scanner, driven by the same config: parse -> model -> emit, the qor_jsondata/qor_yaml pattern. One emitter with minimization settings outputs canonical SGML, XML, or tag-soup HTML. Refined: [BuildEmitter/plan.md](./BuildEmitter/plan.md).

## Handoff

The root tree is terminal - planning is complete, nothing left to refine. To execute, pick the item and run `/implement` or `/to-tickets` against its subtree, starting at item 1 in execution order: the deepest complete plans for item 1 are [DefineConcreteSyntaxConf/plan.md](./DefineConcreteSyntaxConf/plan.md) and its three Level-2 children ([DefineLexicalConfigTypes/plan.md](./DefineConcreteSyntaxConf/DefineLexicalConfigTypes/plan.md), [DefineLimitsAndFeaturesC/plan.md](./DefineConcreteSyntaxConf/DefineLimitsAndFeaturesC/plan.md), [GoldenTestConfig/plan.md](./DefineConcreteSyntaxConf/GoldenTestConfig/plan.md)); items 2-7 each bottom out in their single Level-1 plan listed in Resume.
