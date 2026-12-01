---
Type: Plan
Title: "Build the mode-driven scanner"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Define the token model
    Status: Done
    Content:
  - Title: Build the delimiter trie
    Status: Done
    Content:
  - Title: Implement the automaton core
    Status: Done
    Content:
  - Title: Implement TAG mode
    Status: Done
    Content:
  - Title: Implement REF mode
    Status: Done
    Content:
  - Title: Implement MD, PI and DS modes
    Status: Done
    Content:
  - Title: Golden-test the scanner
    Status: Done
    Content:
---

## Goal

A mode-driven scanner automaton built from the ConcreteSyntax config that emits structured tokens (TagOpen(GI, attrs), Text, Ref, DeclOpen, ...) - the token stream every later layer consumes.

## Context

Parent goal: a qor_sgml library that parses and generates SGML (ISO 8879:1986) as a configurable markup kernel, with XML and HTML as fixed profiles of the same engine.

Parent locked decisions: [D79](../../../agent/DECISIONS.md) one configurable kernel, XML/HTML are profiles; [D80](../../../agent/DECISIONS.md) scanner is a mode-driven automaton built from the config, emitting structured tokens; [D81](../../../agent/DECISIONS.md) entity expansion is lexical, content-level splices into the scanner; [D82](../../../agent/DECISIONS.md) shared feature-gated DTD parser, prolog a separate phase; [D83](../../../agent/DECISIONS.md) pluggable tag inference, well-formedness separate from validation; [D84](../../../agent/DECISIONS.md) emitter driven by the same config; [D85](../../../agent/DECISIONS.md) clause 12 out of scope; [D86](../../../agent/DECISIONS.md) code under `src/components/data/formats/sgml/` following the qor_jsondata pattern.

Config-subtree decisions this scanner inherits: delimiter sets are stored as data (role, string, mode, constraint) and building the trie is the scanner's job; character classification is a code-to-class table with the figure 1 abstract classes as the scanner vocabulary; config types are header-only inside the component; `SGMLREF` and `XML_PROFILE` constants live in `config/profiles.h`.

Sibling root items: Define the concrete-syntax config model (Refined); Reach the XML profile milestone (consumes this scanner's tokens with a well-formedness stack); Build the entity resolver (splices content-level expansions into this scanner's input); Build the DTD parser; Build the structure builder and validator; Build the emitter.

Grammar source of truth: `test/data/sgml_grammar.md` - figure 3 (31 general delimiter roles with recognition modes CON/CXT/DS/GRP/LIT/MD/PI/REF/TAG and contextual constraints GI/ELEM/NMS/DCL/CREF/MSE), figure 4 shortrefs, figures 1-2 character classes, figure 6 quantities, the semantic-constraints list, and the implementation note that the mode/constraint table is normative over the BNF alone.

## Decisions

- [D79](../../../agent/DECISIONS.md), [D80](../../../agent/DECISIONS.md), [D81](../../../agent/DECISIONS.md), [D86](../../../agent/DECISIONS.md) apply unchanged.
- Local: the scanner reads from a stack of input sources, not a raw buffer - the entity resolver (D81) splices content-level expansions by pushing a source, and the scanner never knows the difference.
- Local: the token emission interface is a pull iterator (locked): the consumer drives the scanner one token at a time - required for the prolog-complete-before-content ordering (D82) and the resolver's source-stack splicing.
- Local: input arrives as code points decoded by `qor_unicodetextfilter` upstream (root decision); the scanner never decodes bytes itself.
- Local: contextual constraints that need DTD knowledge (ELEM, and NMS where it depends on declared names) are resolved through a pluggable constraint hook the scanner queries; the default hook is lexical-only (accept), which is what the XML profile milestone needs.
- Local: scanner code is header-only inside the component (D6), one header per mode group under `scanner/`, mirroring the config decision.
- Local: config-dependent normalization (NAMECASE GENERAL for names, NAMECASE ENTITY for entity names) is applied at token emission so later layers see normalized names; raw spans stay available for the emitter's round-trip (D84).
- Local: lexical quantity limits (figure 6: TAGLEN, NAMELEN, LITLEN, etc.) are enforced by the scanner; figure 5 capacity limits belong to the DTD parser and TAGLVL to the structure builder.
- Executed: the default constraint hook rejects `ContextConstraint::ELEM` (not accepts) - in SGMLREF `/` is both ETAGO and a name char, so content-mode `/` is only a net tag when the hook accepts ELEM; the lexical default treats it as text, which is what the XML profile needs.
- Executed: marked-section and XML-comment scanning converts the open `PendingDeclaration` frame in place to `MarkedSection`/`Comment` rather than pushing a new frame - a stale declaration frame under the new one caused spurious EOF errors.
- Executed: the XML CDATA DSO `<![CDATA[` is recognized by the trie as MDO `<![` + name `[CDATA[`; the scanner derives the marked-section name from the DSO substring between MDO and the following `[`, and `Frame::OpenPos` tracks where the open delimiter started for MDC consumption.
- Executed: a comment declaration inside a declaration body does not consume the declaration's MDC (the declaration still emits DeclClose); XML `<!--` reuses the PendingDeclaration frame as Comment and does consume MDC.

## Define the token model

Create `src/components/data/formats/sgml/scanner/tokens.h`: the structured token vocabulary D80 requires - Text (span), TagOpen {GI, attributes}, TagClose {GI}, EmptyTag {GI}, NetTag, Attribute {name, value spec: literal / name / omitted / default}, Ref {general-entity name, parameter-entity name, character reference (number + syntax reference), shortref}, DeclOpen/DeclClose (MDO/MDC), Comment (the COM `--...--` comment declaration body, the spelling XML `<!-- -->` uses), PI (PIO/PIC), LitOpen/LitClose, the GRP-mode operator tokens (GRPO/GRPC/DSO/DSC/AND/OR/SEQ/OPT/REP/PLUS/MINUS/RNI), marked-section open/close, ShunnedChar, EndOfInput; each token carries its figure 3 role plus payload. Header-only. Stop condition: compiles inside `qor_sgml`.

## Build the delimiter trie

Create `src/components/data/formats/sgml/scanner/delimitertrie.h`: a trie built from the ConcreteSyntax general + shortref delimiter sets; lookup is longest match at the current position, filtered by the active recognition modes and the contextual-constraint hook; resolves the figure 3 collisions (`</` vs `<`, `--` vs `-`, `]]` vs `]`, `&#` vs `#`, `<?` vs `<`) by longest-match plus mode filtering. Pure data-driven - no syntax knowledge beyond the config. Stop condition: compiles inside `qor_sgml`.

## Implement the automaton core

Create `src/components/data/formats/sgml/scanner/scanner.h`: the pushdown automaton - a mode stack seeded at CON/text, the figure 3 mode-entry table, the input-source stack (see Decisions), shunned-character filtering, RS/RE/SEP/SPACE handling per figure 2, text accumulation flushed as a Text token before any delimiter, LIT mode (enter on LIT/LITA, accumulate verbatim to the matching close or RE/RS), and the token emission interface: a pull iterator the consumer drives (locked - see Decisions). Stop condition: compiles inside `qor_sgml`.

## Implement TAG mode

Create `src/components/data/formats/sgml/scanner/tagmode.h`: STAGO/ETAGO recognition under the GI constraint (a name-start must follow; `/` for ETAGO), NET under the ELEM hook, name recognition per the naming rules with NAMECASE GENERAL normalization and NAMELEN/TAGLEN quantity checks, VI attribute separators, attribute names and value specs (literal values enter LIT mode, name values, omitted/default attributes per the SHORTTAG feature flags), the `/` empty-tag spelling, TAGC close. Stop condition: compiles inside `qor_sgml`.

## Implement REF mode

Create `src/components/data/formats/sgml/scanner/refmode.h`: ERO general-entity reference terminated by REFC, PERO parameter-entity reference, CRO character reference (numeric form resolved through the syntax-reference character set, with the CREF constraint keeping `--` out of character-reference position), figure 4 shortref recognition when the SHORTREF feature is on; emits Ref tokens without expanding - expansion is the entity resolver's job (D81). Stop condition: compiles inside `qor_sgml`.

## Implement MD, PI and DS modes

Create `src/components/data/formats/sgml/scanner/mdmode.h`: MDO/MDC declaration open/close, PIO/PIC processing instruction, DS mode for the declaration separator, marked sections (MDO + `-` for CDATA/RCDATA, `[]` marked-section open, MSC `]]` under the MSE constraint), comment declarations (COM `--...--` recognized per the CREF constraint, emitted as Comment tokens - the XML `<!-- -->` spelling), data tags (DTGO/DTGC) gated by the DATATAG feature flag; non-comment declaration bodies pass through as DeclOpen ... Text ... DeclClose tokens for the DTD parser (D82). Stop condition: compiles inside `qor_sgml`.

## Golden-test the scanner

Create `test/components/formats/sgml/scanner_tests.cpp`, add it to the `QORTestSGML` sources in `test/components/formats/sgml/CMakeLists.txt`, and call it from `test/components/formats/sgml/main.cpp` (the app the config subtree creates): feed documents through the scanner under `SGMLREF` and `XML_PROFILE` and assert the token streams - a tag with literal and name attributes, empty tag, net tag, literal mode, general/parameter/character references, shortrefs, a CDATA marked section, a PI, a comment declaration, a declaration pass-through, shunned characters, NAMECASE normalization; run the app. Stop condition: QORTestSGML exits 0.
