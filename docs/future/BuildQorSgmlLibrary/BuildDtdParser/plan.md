---
Type: Plan
Title: "Build the DTD parser"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Define the DTD model types
    Status: Atomic
    Content:
  - Title: Implement the declaration parameter tokenizer
    Status: Atomic
    Content:
  - Title: Implement the element declaration parser
    Status: Atomic
    Content:
  - Title: Implement the ATTLIST parser
    Status: Atomic
    Content:
  - Title: Implement the entity declaration parser
    Status: Atomic
    Content:
  - Title: Implement the prolog and subset dispatcher
    Status: Atomic
    Content:
  - Title: Wire the DTD parse entry point
    Status: Atomic
    Content:
  - Title: Golden-test the DTD parser
    Status: Atomic
    Content:
---

## Goal

The DTD parser (L3): parse ELEMENT/ATTLIST/ENTITY/NOTATION (plus SHORTREF/USEMAP for SGML) into a DTD model - content-model trees, attribute tables, entity tables - with XML's DTD as a strict subset of the same feature-gated parser, and the prolog as a separate phase that completes before SGML content is parsed.

## Context

Parent goal: a qor_sgml library that parses and generates SGML (ISO 8879:1986) as a configurable markup kernel, with XML and HTML as fixed profiles of the same engine.

Parent locked decisions: [D79](../../../agent/DECISIONS.md) one configurable kernel, XML/HTML are profiles; [D80](../../../agent/DECISIONS.md) scanner is a mode-driven automaton built from the config, emitting structured tokens; [D81](../../../agent/DECISIONS.md) entity expansion is lexical, content-level splices into the scanner, parameter entities feed the DTD parser; [D82](../../../agent/DECISIONS.md) shared feature-gated DTD parser, prolog a separate phase; [D83](../../../agent/DECISIONS.md) pluggable tag inference, well-formedness separate from validation; [D84](../../../agent/DECISIONS.md) emitter driven by the same config; [D85](../../../agent/DECISIONS.md) clause 12 out of scope; [D86](../../../agent/DECISIONS.md) code under `src/components/data/formats/sgml/` following the qor_jsondata pattern.

Config-subtree decisions this parser inherits: config types are header-only inside the component; `SGMLREF` and `XML_PROFILE` constants live in `config/profiles.h`; feature flags (MINIMIZE OMITTAG/SHORTTAG/DATATAG/RANK/NAMECASE/CONCUR/SUBDOC/FORMAL, LINK, OTHER) in `config/features.h`; figure 5 capacities and figure 6 quantities in `config/quantities.h`; NAMECASE GENERAL/ENTITY carried by the naming rules in `config/naming.h`.

Scanner-subtree decisions this parser inherits: declaration bodies pass through as DeclOpen ... Text ... DeclClose tokens for the DTD parser (D82) - the scanner does not parse them; the token vocabulary in `scanner/tokens.h` includes the GRP-mode operator tokens (GRPO/GRPC/DSO/DSC/AND/OR/SEQ/OPT/REP/PLUS/MINUS/RNI) and LitOpen/LitClose; NAMECASE GENERAL normalization is applied at token emission, so DTD names arrive normalized; contextual constraints needing DTD knowledge resolve through the scanner's pluggable constraint hook - the DTD model built here later feeds it.

XML-milestone decisions this parser inherits: `model/document.h` is the shared tree and `parser/wfparser.h` parses content with no DTD; this plan adds the prolog phase (D82) and the DTD model the structure builder and validator consume; diagnostics are qor_error entries carrying byte offsets, first error stops the parse.

Entity-resolver decisions this parser inherits: `entities/entitymodel.h` defines EntityRecord, GeneralEntityTable, ParameterEntityTable, ShortrefMap and the USEMAP association table - this parser populates them, the resolver queries them; `entities/paramexpand.h` splices parameter-entity references in ps/ts/ds at token level into the declaration stream feeding this parser, enforcing constraint 3; entity tables are keyed by NAMECASE ENTITY-normalized names.

Sibling root items: Define the concrete-syntax config model (Refined); Build the mode-driven scanner (Refined); Reach the XML profile milestone (Refined); Build the entity resolver (Refined); Build the structure builder and validator (consumes this DTD model: content-model matching, OMITTAG minimization settings, USEMAP associations, declared-before-use checks); Build the emitter.

Grammar source of truth: `test/data/sgml_grammar.md` - [7]-[9] prolog/other prolog/base document type declaration, [110]-[115] document type declaration and the dtd subset sets (entity set, element set, short reference set), [116]-[140] element declarations (element type, name groups, ranked element/group, omitted tag minimization, declared content, content model, model groups, connectors, occurrence indicators, PCDATA, data tag groups, exclusions/inclusions), [141]-[147] attribute definition list declarations (declared value types, NOTATION value, default values), [148]-[149] notation declarations, [101]-[109] entity declarations, [150]-[153] SHORTREF mapping and USEMAP declarations, [65]-[71] ps/ts/ds, [72] associated element type, [73]-[76] external identifier and minimum literal, figure 5 capacities (NAMELVL, GRP, EXC, ATT, ATTC); semantic constraints 2 (declared before use, redefinition ignored), 3 (parameter entities expand to complete parameters/declarations), 6 (attribute validity from the associated ATTLIST), 8 (document type names unique within a prolog); clause 12 [154]-[170] LINKTYPE/LINK/USELINK out of scope (D85).

## Decisions

- [D79](../../../agent/DECISIONS.md), [D81](../../../agent/DECISIONS.md), [D82](../../../agent/DECISIONS.md), [D86](../../../agent/DECISIONS.md) apply unchanged.
- Local: the DTD parser populates the entity resolver's `entitymodel.h` types (entity tables, ShortrefMap, USEMAP associations) - single source of truth for those tables; this plan adds `dtd/dtdmodel.h` for ElementDecl, AttributeDecl, NotationDecl, content-model trees, and the Dtd aggregate.
- Local: declaration bodies are re-tokenized into parameters by a dedicated tokenizer - the scanner passes them through raw (D82); parameter-entity references in ps/ts/ds arrive already spliced at token level from the resolver's `paramexpand.h`.
- Local: feature gates read the config's feature flags - SHORTTAG gates SHORTREF/USEMAP declarations, DATATAG gates data tag groups, RANK gates ranked names, OMITTAG gates omitted-tag minimization specs, LINK gates LINKTYPE; LINKTYPE/LINK/USELINK productions are never parsed (D85). XML-only rejections with no config flag (NUTOKEN/NUTOKENS declared values, CURRENT/CONREF defaults, bracketed-text entity text forms) are gated by an `xml_subset` parser option set by the XML entry point.
- Local: content models are stored as syntax trees (model groups with connectors and occurrence indicators, exceptions as exclusions/inclusions name groups); compiling groups into regex-like matchers is the validator's job (root item 6), not this parser's.
- Local: figure 5 capacities (NAMELVL, GRP, EXC, ATT, ATTC) are enforced here and are the single owner of capacity limits; figure 6 lexical quantities belong to the scanner, TAGLVL to the structure builder - the validity checker does not re-enforce limits; document type name uniqueness (constraint 8) is enforced by the prolog dispatcher; diagnostics are qor_error with byte offsets, first error stops - no recovery, matching the XML milestone.
- Local: the prolog phase ends at the close of the base DOCTYPE; content after it is left to the structure builder (D82).

## Define the DTD model types

Create `src/components/data/formats/sgml/dtd/dtdmodel.h`: ElementDecl {element type: GI | name group | ranked element/group [117]-[121], omitted tag minimization [122]-[124], declared content CDATA/RCDATA/EMPTY [125] or content-model tree [126]-[137], exceptions [138]-[140]}; the content-model node tree (model group {connector, occurrence indicator}, PCDATA, element token, data tag group [133]-[137]); AttributeDecl {name, declared value type [145] incl. NOTATION name group [146] and name token group [68], default value [147] FIXED/REQUIRED/CURRENT/CONREF/IMPLIED/literal}; NotationDecl [148]-[149]; DoctypeDecl {name, external identifier [73], subset}; the Dtd aggregate holding element/attribute/notation tables keyed by NAMECASE GENERAL-normalized names plus references to the resolver's GeneralEntityTable, ParameterEntityTable, ShortrefMap and USEMAP tables. Header-only. Stop condition: compiles inside `qor_sgml`.

## Implement the declaration parameter tokenizer

Create `src/components/data/formats/sgml/dtd/decltokens.h`: re-tokenize the scanner's DeclOpen ... Text ... DeclClose declaration bodies into parameters per [65]-[71] - names, name tokens, numbers, parameter literals [66] (LitOpen/LitClose spans), the GRP-mode operator tokens (GRPO/GRPC/AND/OR/SEQ/OPT/REP/PLUS/MINUS/RNI), keywords; this tokenizer is the call site that invokes the resolver's `paramexpand.h` when a parameter-entity reference appears in ps/ts/ds (constraint-3 splices arrive here); comments and PIs skipped per ps/ds. Stop condition: compiles inside `qor_sgml`.

## Implement the element declaration parser

Create `src/components/data/formats/sgml/dtd/elementdecl.h`: parse [116]-[140] into ElementDecl - element type alternatives including ranked element/group (RANK gate) and name groups, omitted tag minimization (OMITTAG gate), declared content, content models with nested model groups, connectors, occurrence indicators, PCDATA, element tokens, data tag groups (DATATAG gate), exclusions/inclusions; enforce the figure 5 capacities NAMELVL and GRP. Stop condition: compiles inside `qor_sgml`.

## Implement the ATTLIST parser

Create `src/components/data/formats/sgml/dtd/attlist.h`: parse [141]-[147] - associated element type [72] (GI or name group), attribute definitions [143]-[147], declared value types [145] including NOTATION name groups [146] (notation names must be declared) and name token groups, default values [147] (FIXED + value, REQUIRED/IMPLIED; CURRENT/CONREF rejected under `xml_subset`); populate the attribute table keyed by associated element type, enforce ATT/ATTC capacities. Stop condition: compiles inside `qor_sgml`.

## Implement the entity declaration parser

Create `src/components/data/formats/sgml/dtd/entitydecl.h`: parse [101]-[109] ENTITY declarations into the resolver's `entitymodel.h` records - general/parameter kind, entity name, entity text forms (parameter literal [66], CDATA/SDATA/PI data text, bracketed text rejected under `xml_subset`), external identifier [73]-[76] (SYSTEM/PUBLIC, public id + optional system id), entity type SUBDOC/NDATA + notation name [109] (notation must be declared); enforce ENTCAP/ENTCHCAP capacities and the declared-before-use/redefinition-ignored semantics (constraint 2) at insertion. Stop condition: compiles inside `qor_sgml`.

## Implement the prolog and subset dispatcher

Create `src/components/data/formats/sgml/dtd/prolog.h`: parse [7]-[9] prolog and [110]-[115] the document type declaration and dtd subset sets - dispatch ELEMENT/ATTLIST/ENTITY to the declaration parsers (entity declarations to `entitydecl.h`), handle NOTATION [148]-[149], SHORTREF [150]-[151] and USEMAP [152]-[153] (SHORTTAG gate) into the ShortrefMap/USEMAP tables; skip comments/PIs/s per [8]; enforce document type name uniqueness (constraint 8); LINKTYPE/LINK/USELINK [154]-[170] are not parsed (D85); stop at the close of the base DOCTYPE, leaving content to the structure builder (D82). Stop condition: compiles inside `qor_sgml`.

## Wire the DTD parse entry point

Extend `src/components/data/formats/sgml/sgml.cpp` and its public header: `parse_dtd(input, const ConcreteSyntax& cfg)` chaining scanner -> prolog dispatcher, returning a Dtd or qor_error diagnostics with byte offsets; the XML_PROFILE entry point sets the `xml_subset` gate. One edit; stop condition: compiles and links into `qor_sgml`.

## Golden-test the DTD parser

Create `test/components/formats/sgml/dtd_tests.cpp`, add it to the `QORTestSGML` sources in `test/components/formats/sgml/CMakeLists.txt`, and call it from `test/components/formats/sgml/main.cpp` (the app the config subtree creates): assert parsed models for an ELEMENT with a mixed content model plus exclusions/inclusions, ranked names, an ATTLIST with FIXED/REQUIRED/IMPLIED defaults and a NOTATION declared value, ENTITY declarations (parameter literal, CDATA, SDATA, external with NDATA), SHORTREF + USEMAP, a parameter entity spliced into a declaration, an element set spanning multiple ATTLISTs for one element; assert errors for a duplicate document type name, an undeclared NOTATION reference, a capacity overflow, and `xml_subset` rejections (NUTOKEN declared value, SHORTREF under XML_PROFILE); run the app. Stop condition: QORTestSGML exits 0.
