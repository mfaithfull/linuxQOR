---
Type: Plan
Title: "Build the entity resolver"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Define the entity model
    Status: Atomic
    Content:
  - Title: Implement the content-level expander
    Status: Atomic
    Content:
  - Title: Implement shortref expansion
    Status: Atomic
    Content:
  - Title: Implement parameter-entity expansion
    Status: Atomic
    Content:
  - Title: Implement external entity sourcing
    Status: Atomic
    Content:
  - Title: Repoint the XML parser at the resolver
    Status: Atomic
    Content:
  - Title: Golden-test the entity resolver
    Status: Atomic
    Content:
---

## Goal

The entity resolver (L2): content-level expansion (general entities, character references, shortrefs, SDATA/CDATA) that splices back into the scanner input - entity expansion in SGML is lexical - plus declaration-level expansion (parameter entities in ps/ts/ds) that feeds the DTD parser; XML reuses only the predefined-entity + charref subset.

## Context

Parent goal: a qor_sgml library that parses and generates SGML (ISO 8879:1986) as a configurable markup kernel, with XML and HTML as fixed profiles of the same engine.

Parent locked decisions: [D79](../../../agent/DECISIONS.md) one configurable kernel, XML/HTML are profiles; [D80](../../../agent/DECISIONS.md) scanner is a mode-driven automaton built from the config, emitting structured tokens; [D81](../../../agent/DECISIONS.md) entity expansion is lexical, content-level splices into the scanner, parameter entities feed the DTD parser; [D82](../../../agent/DECISIONS.md) shared feature-gated DTD parser, prolog a separate phase; [D83](../../../agent/DECISIONS.md) pluggable tag inference, well-formedness separate from validation; [D84](../../../agent/DECISIONS.md) emitter driven by the same config; [D85](../../../agent/DECISIONS.md) clause 12 out of scope; [D86](../../../agent/DECISIONS.md) code under `src/components/data/formats/sgml/` following the qor_jsondata pattern.

Config-subtree decisions this resolver inherits: config types are header-only inside the component; `SGMLREF` and `XML_PROFILE` constants live in `config/profiles.h`; the naming rules carry NAMECASE ENTITY, the figure 6 quantities (ENTLVL) are config data.

Scanner-subtree decisions this resolver inherits: the scanner reads from a stack of input sources - the resolver splices content-level expansions by pushing a source and the scanner never knows the difference (this is the splice mechanism D81 relies on); REF mode emits Ref tokens (general-entity name, parameter-entity name, character reference, shortref) without expanding - expansion is this resolver's job; declaration bodies pass through as DeclOpen ... Text ... DeclClose tokens for the DTD parser.

XML-milestone decisions this resolver inherits: predefined-entity and character-reference resolution is inline in `parser/xmlrefs.h` as the XML subset of D81 until this resolver lands, which replaces that subset; `parser/wfparser.h` routes Ref tokens through it.

Sibling root items: Define the concrete-syntax config model (Refined); Build the mode-driven scanner (Refined); Reach the XML profile milestone (Refined - its inline xmlrefs subset is replaced here); Build the DTD parser (populates the entity and shortref tables this resolver defines and queries); Build the structure builder and validator; Build the emitter.

Grammar source of truth: `test/data/sgml_grammar.md` - [59]-[62] general/parameter-entity and character references, [101]-[109] entity declarations (entity text forms: parameter literal, CDATA/SDATA/PI data text, bracketed text, external entity specification with entity type SUBDOC/NDATA), [46] replaceable character data, [65]/[67]/[70]/[71] ps/ts/ds carrying parameter-entity references, [73] external identifier (SYSTEM/PUBLIC + system identifier), [150]/[152] SHORTREF mapping and USEMAP declarations, figure 4 shortref delimiters, figure 6 ENTLVL; semantic constraint 2 (declared before use except charrefs and `#DEFAULT`; redefinition ignored, not an error) and constraint 3 (parameter entities expand to zero or more complete consecutive parameters, or complete declarations for ds, ending within the same declaration).

## Decisions

- [D79](../../../agent/DECISIONS.md), [D80](../../../agent/DECISIONS.md), [D81](../../../agent/DECISIONS.md), [D82](../../../agent/DECISIONS.md), [D86](../../../agent/DECISIONS.md) apply unchanged.
- Local: the resolver defines the entity record, entity table, and shortref map types; the DTD parser (root item 5) populates them during prolog parsing - the resolver is a consumer that queries them by reference, so this subtree lands before the DTD parser without depending on it.
- Local: content-level expansion is source-stack splicing (scanner decision) - the resolver never re-enters the scanner recursively; figure 6 ENTLVL bounds the depth of entity sources on the stack.
- Local: entity text forms map to source kinds - literal and CDATA entity text is re-scanned as normal content (a normal source), SDATA entity text is pushed as a literal source the scanner reads as text only (no markup recognition, like marked-section content), PI entity text is emitted as a PI token.
- Local: parameter-entity expansion is token-level: the resolver re-scans the entity text and splices tokens into the declaration token stream feeding the DTD parser and the SGML declaration parser, enforcing constraint 3 at token boundaries.
- Local: entity tables are keyed by NAMECASE ENTITY-normalized names (SGMLREF: ENTITY NO - case-sensitive; XML_PROFILE: case-sensitive).
- Local: external entities resolve through a pluggable identifier-to-input-source provider; the default provider resolves SYSTEM identifiers relative to the referring entity, PUBLIC identifiers are recorded and reported unresolved (catalog resolution deferred); NDATA (unparsed) entities are never expanded - the notation name plus external identifier is surfaced to the application; the SUBDOC entity type is recorded in the model but subdocument parsing is out of scope for this effort.
- Local: shortref expansion splices the mapped string back into the scanner input with SRSC reset - shortref use inside an expansion is off until re-enabled.

## Define the entity model

Create `src/components/data/formats/sgml/entities/entitymodel.h`: the shared vocabulary the DTD parser populates and the resolver queries - EntityRecord {NAMECASE ENTITY-normalized name, general/parameter kind, content form: literal text / CDATA / SDATA / PI / external, external identifier {SYSTEM or PUBLIC + public id, optional system id} [73], entity type SUBDOC / NDATA + notation name [109], source span}; GeneralEntityTable and ParameterEntityTable keyed by normalized name with declared-before-use and redefinition-ignored lookup semantics (constraint 2); ShortrefMap {map name, delimiter-string to entity-name entries [150]} plus the USEMAP association table [152]; header-only (D6). Stop condition: compiles inside `qor_sgml`.

## Implement the content-level expander

Create `src/components/data/formats/sgml/entities/contentexpand.h`: resolve the scanner's Ref tokens against the entity tables - general entity references [59] including the bare-ERO `#DEFAULT` reference - by splicing the entity text as a new input source on the scanner's source stack (D81): literal/CDATA text re-scanned as normal content, SDATA text pushed as a literal no-markup source, PI entity text emitted as a PI token; character references [62] (numeric forms resolved through the syntax-reference character set; the function-name form [63] resolves `RE`/`RS`/`SPACE`/`SEP` and declared function names against the config's FUNCTION clause mapping - there is no FNC character class in the grammar); declared-before-use error except charrefs and `#DEFAULT`, redefinition ignored, ENTLVL nesting bound. Stop condition: compiles inside `qor_sgml`.

## Implement shortref expansion

Create `src/components/data/formats/sgml/entities/shortrefexpand.h`: expand the scanner's shortref Ref tokens (figure 4) through the ShortrefMap in effect for the current element per USEMAP [152] - splice the mapped entity's string back into the scanner input with SRSC reset (shortref use off inside the expansion until re-enabled); a mapping whose string contains markup is re-scanned as normal content. Stop condition: compiles inside `qor_sgml`.

## Implement parameter-entity expansion

Create `src/components/data/formats/sgml/entities/paramexpand.h`: expand parameter entity references [60] in ps/ts/ds declaration text [65][67][70][71] at token level - re-scan the entity text and splice tokens into the declaration stream feeding the DTD parser and the SGML declaration parser; enforce constraint 3 (zero or more complete consecutive parameters, or complete declarations for ds, ending within the same declaration), declared-before-use, redefinition ignored, ENTLVL bound. Stop condition: compiles inside `qor_sgml`.

## Implement external entity sourcing

Create `src/components/data/formats/sgml/entities/external.h`: the pluggable external-identifier-to-input-source provider hook; the default provider resolves SYSTEM identifiers relative to the referring entity, PUBLIC identifiers are recorded and reported unresolved; NDATA entities are never expanded - the notation name plus external identifier is surfaced to the application; SUBDOC is recorded only (subdocument parsing out of scope). Stop condition: compiles inside `qor_sgml`.

## Repoint the XML parser at the resolver

Edit `src/components/data/formats/sgml/parser/wfparser.h` to route Ref tokens through the content-level expander seeded with the five predefined entities (`amp lt gt quot apos`) under XML_PROFILE, and delete `parser/xmlrefs.h` (its character-reference logic now lives in `contentexpand.h`). Stop condition: the XML milestone's golden tests still pass - QORTestSGML exits 0.

## Golden-test the entity resolver

Create `test/components/formats/sgml/entity_tests.cpp`, add it to the `QORTestSGML` sources in `test/components/formats/sgml/CMakeLists.txt`, and call it from `test/components/formats/sgml/main.cpp` (the app the config subtree creates), populating the entity tables and shortref maps programmatically (the DTD parser fills them in production): assert expansion of a general entity containing markup, CDATA vs SDATA (markup inside SDATA stays text), `#DEFAULT` via bare ERO, decimal/hex/function-name character references, a parameter entity spliced into declaration text, a constraint-3 violation error, a declared-before-use error, redefinition ignored, ENTLVL overflow, shortref expansion with SRSC reset; run the app. Stop condition: QORTestSGML exits 0.
