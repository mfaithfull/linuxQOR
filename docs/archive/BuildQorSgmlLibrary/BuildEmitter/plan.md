---
Type: Plan
Title: "Build the emitter"
Parent: ../plan.md
Level: 1
Cursor: 6
Items:
  - Title: Define the emit options model
    Status: Done
    Content:
  - Title: Implement the text escaping policy
    Status: Done
    Content:
  - Title: Implement the core emitter
    Status: Done
    Content:
  - Title: Implement minimized SGML output
    Status: Done
    Content:
  - Title: Wire the emit entry point
    Status: Done
    Content:
  - Title: Golden-test the emitter
    Status: Done
    Content:
---

## Goal

The emitter (L6): a mirror of the scanner driven by the same ConcreteSyntax config - parse -> model -> emit (D84) - where one emitter with minimization settings outputs canonical SGML, XML, or tag-soup HTML.

## Context

Parent goal: a qor_sgml library that parses and generates SGML (ISO 8879:1986) as a configurable markup kernel, with XML and HTML as fixed profiles of the same engine.

Parent locked decisions: [D79](../../../agent/DECISIONS.md) one configurable kernel, XML/HTML are profiles; [D80](../../../agent/DECISIONS.md) scanner is a mode-driven automaton built from the config, emitting structured tokens; [D81](../../../agent/DECISIONS.md) entity expansion is lexical; [D82](../../../agent/DECISIONS.md) shared feature-gated DTD parser, prolog a separate phase; [D83](../../../agent/DECISIONS.md) pluggable tag inference, well-formedness separate from validation; [D84](../../../agent/DECISIONS.md) emitter driven by the same config, parse -> model -> emit; [D85](../../../agent/DECISIONS.md) clause 12 out of scope; [D86](../../../agent/DECISIONS.md) code under `src/components/data/formats/sgml/` following the qor_jsondata pattern.

Config-subtree decisions this emitter inherits: config types are header-only inside the component; `SGMLREF` and `XML_PROFILE` constants live in `config/profiles.h`; delimiter sets are stored as data (role, string, recognition mode, contextual constraint) - the emitter reads the same role table the scanner's trie is built from; character classification is a code-to-class table over the figure 1 abstract classes; NAMECASE GENERAL/ENTITY is carried by the naming rules.

Scanner-subtree decisions this emitter inherits: NAMECASE normalization is applied at token emission and raw spans stay available for the emitter's round-trip (D84) - the emitter's fidelity source.

XML-milestone decisions this emitter inherits: `model/document.h` is the shared tree (Document with optional XML declaration info, Element, Attribute with normalized value plus raw span, Text, PI, Comment) this emitter consumes; the XML declaration is recorded on the Document node, not kept as a PI.

DTD-parser decisions this emitter inherits: `dtd/dtdmodel.h` holds ElementDecl with the omitted tag minimization specs [122]-[124] the minimized-output mode reads; entity tables and ShortrefMaps live in `entities/entitymodel.h`.

Structure-builder decisions this emitter inherits: `parse_sgml` returns a Document with the Dtd attached - the minimized-output mode reads that Dtd; the SGML declaration parser [171]-[199] is owned by no root item, so the emitter is handed a programmatically constructed `ConcreteSyntax` (SGMLREF / XML_PROFILE) exactly as the parse entry points are.

Sibling root items: Define the concrete-syntax config model (Refined); Build the mode-driven scanner (Refined - this is its mirror); Reach the XML profile milestone (Refined - XML_PROFILE + no minimization is its output mode); Build the entity resolver (Refined - entity tables feed the escaping policy); Build the DTD parser (Refined - minimization specs feed minimized output); Build the structure builder and validator (Refined - its tree is this emitter's input).

Grammar source of truth: `test/data/sgml_grammar.md` - figure 3 general delimiter roles/strings (the output alphabet), figure 7 reference concrete syntax, [15]-[23] the minimized start-tag/end-tag spellings to generate (empty [16], net-enabling [18], null end tag [23]), [122]-[124] omitted tag minimization specs, [125] declared content (CDATA/RCDATA content re-emitted as marked sections), [59]-[62] general-entity and character references (the escaping targets), [195]-[198] feature use with SHORTTAG/OMITTAG flags [196], NAMECASE GENERAL in the naming rules [189]; semantic constraints 4 (tag omission requires OMITTAG YES plus per-element O/-) and 5 (minimized tags require SHORTTAG YES; empty/net tags only in the base document instance).

## Decisions

- [D79](../../../agent/DECISIONS.md), [D80](../../../agent/DECISIONS.md), [D84](../../../agent/DECISIONS.md), [D86](../../../agent/DECISIONS.md) apply unchanged.
- Local: the correctness criterion is round-trip - re-parsing emitted output under the same ConcreteSyntax yields an equivalent tree; the golden tests use that as the oracle.
- Local: `EmitOptions` is separate from `ConcreteSyntax` - the config says what the syntax is, the options say how far to minimize (none / SHORTTAG spellings / full OMITTAG) and how to escape; XML_PROFILE + no minimization is canonical XML output.
- Local: escaping choice for a text run: literal when no character or sequence would be recognized as a delimiter in the target syntax; otherwise prefer a general-entity reference when a suitable entity is declared or predefined, then a character reference, then a CDATA marked section for markup-heavy runs; the preference order is selectable via options.
- Local: raw spans (kept by the scanner and the tree) are re-emitted verbatim when the emit config equals the parse config; otherwise names and values are re-emitted from the normalized forms with NAMECASE GENERAL folding applied on output.
- Local: minimized output reads the Dtd attached by `parse_sgml` for the per-element [122]-[124] specs; without a Dtd only SHORTTAG spellings (empty tags, attribute minimization) are available, and net-enabling/null tags require OMITTAG YES plus the per-element spec (constraints 4-5).
- Local: the emitter outputs the document instance only - SGML declaration emission and DTD/prolog emission are out of scope for this effort (the architecture diagram wires only TREE + CFG -> EMIT).
- Local: the emitter writes into a `std::string` sink; no streaming or incremental API in this effort.

## Define the emit options model

Create `src/components/data/formats/sgml/emit/emitoptions.h`: the `EmitOptions` struct the emitter reads alongside the ConcreteSyntax - minimization level (none / shorttag / omit_tag), escaping preference (entity / charref / cdata preference order), attribute quoting override (defaults to the config QUOTATION delimiter), XML-declaration toggle (emit when the Document carries one), and a prefer-raw-spans flag. Header-only (D6). Stop condition: compiles inside `qor_sgml`.

## Implement the text escaping policy

Create `src/components/data/formats/sgml/emit/escape.h`: given a text run, the ConcreteSyntax, and the entity tables, choose the output form - literal when nothing in the run would be recognized as a delimiter or shunned character in the target syntax (longest-match against the figure 3 delimiter strings, `]]` kept out of content that could close a marked section, `--` out of comment-adjacent positions); otherwise a general-entity reference when a suitable declared or predefined entity exists, a character reference (numeric form in the syntax-reference character set), or a CDATA marked section for markup-heavy runs; the preference order comes from `EmitOptions`. Header-only. Stop condition: compiles inside `qor_sgml`.

## Implement the core emitter

Create `src/components/data/formats/sgml/emit/emitter.h`: walk `model/document.h` and write the document instance into a `std::string` under the ConcreteSyntax - start/end tags with the config STAGO/ETAGO/TAGC, attributes with names folded per NAMECASE GENERAL and values quoted per QUOTATION (literal values always under XML_PROFILE), Text through the escaping policy, CDATA/RCDATA declared content re-emitted as marked sections, PI and Comment through the config delimiters, the XML declaration emitted first when the Document carries one and the option is on; raw spans re-emitted verbatim when the emit config equals the parse config, normalized forms otherwise. Header-only. Stop condition: compiles inside `qor_sgml`.

## Implement minimized SGML output

Create `src/components/data/formats/sgml/emit/minimize.h`: the minimization layer over the core emitter - empty-element/empty-tag spellings and attribute minimization gated by SHORTTAG (constraint 5), net-enabling start tags [18] closed by null end tags [23] and omitted start/end tags gated by OMITTAG YES plus the per-element [122]-[124] specs read from the Dtd attached to the Document (constraint 4), EMPTY elements omitting the end tag; the none level (XML_PROFILE default) emits every tag explicitly. Header-only. Stop condition: compiles inside `qor_sgml`.

## Wire the emit entry point

Extend `src/components/data/formats/sgml/sgml.cpp` and its public header: `emit(const Document&, const ConcreteSyntax& cfg, const EmitOptions& opts)` returning the emitted string or qor_error diagnostics (e.g. minimized output requested without a Dtd where the spec is required); chains escape -> emitter -> minimize. One edit; stop condition: compiles and links into `qor_sgml`.

## Golden-test the emitter

Create `test/components/formats/sgml/emit_tests.cpp`, add it to the `QORTestSGML` sources in `test/components/formats/sgml/CMakeLists.txt`, and call it from `test/components/formats/sgml/main.cpp` (the app the config subtree creates): assert round-trip parse -> emit -> re-parse tree equivalence under `XML_PROFILE` (canonical XML: nested elements, quoted attributes, CDATA sections, comments, PIs, XML declaration) and under `SGMLREF`; assert minimized SGML output (net-enabling start tag closed by a null end tag, omitted start/end tags per the attached Dtd, empty tag) re-parses to the same tree; assert the `HTML_PROFILE` config (SGMLREF minimization on, case-insensitive names) emits and re-parses; assert escaping choices - a declared entity preferred, a character reference, a CDATA marked section for a markup-heavy run - and that each re-scans to the original text; run the app. Stop condition: QORTestSGML exits 0.

## Resume

Cursor 6 - all six items executed: `emit/emitoptions.h` (MinimizeLevel None/ShortTag/OmitTag, EscapePreference Entity/CharRef/CData, XML-declaration toggle, prefer-raw-spans flag, quote override), `emit/escape.h` (delimiter/shun/UNUSED-aware text escaping with entity-then-charref fallback, CDATA marked-section choice, LIT/LITA quote selection, raw-span re-emission), `emit/emitter.h` (Document walk into a `std::string` under the config: STAGO/ETAGO/TAGC tags, VI-separated quoted attributes, CDATA/RCDATA declared content re-emitted as marked sections, PI/Comment through config delimiters, XML declaration first), `emit/minimize.h` (SHORTTAG empty tags per constraint 5; OMITTAG start/end omission and net-enabling [18] tags per constraints 4-5 read from the Dtd's [122]-[124] specs), `sgml.h` inline `emit()` entry point with diagnostics for OMITTAG requests without a Dtd, and `emit_tests.cpp` golden tests wired into `QORTestSGML`. Fixes during verification: `Utf8FromU32` was duplicated in `escape.h` and `entities/external.h` (escape.h now reuses external.h's), `escape.h` needed the `model/document.h` include, and `entities/contentexpand.h` `ResolveCharacterCode` rejected class-`None` codes, so numeric charrefs to function characters (`&#38;`, `&#37;`) failed to resolve - it now rejects only UNUSED/shunned/out-of-range codes. QORTestSGML exits 0 with 91/91 tests passing.
