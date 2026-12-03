---
Type: Plan
Title: "Reach the XML profile milestone"
Parent: ../plan.md
Level: 1
Cursor: 5
Items:
  - Title: Define the document tree model
    Status: Done
    Content:
  - Title: Resolve predefined entities and character references
    Status: Done
    Content:
  - Title: Implement the well-formedness stack parser
    Status: Done
    Content:
  - Title: Wire the XML parse entry point
    Status: Done
    Content:
  - Title: Golden-test the XML milestone
    Status: Done
    Content:
---

## Goal

The de-risking gate: the ConcreteSyntax config + mode-driven scanner + a plain well-formedness stack parse an XML document to a tree under the fixed XML_PROFILE - proving the kernel end-to-end before any SGML-only feature exists, and yielding a useful, testable XML parser early.

## Context

Parent goal: a qor_sgml library that parses and generates SGML (ISO 8879:1986) as a configurable markup kernel, with XML and HTML as fixed profiles of the same engine.

Parent locked decisions: [D79](../../../agent/DECISIONS.md) one configurable kernel, XML/HTML are profiles; [D80](../../../agent/DECISIONS.md) scanner is a mode-driven automaton built from the config, emitting structured tokens; [D81](../../../agent/DECISIONS.md) entity expansion is lexical, content-level splices into the scanner; [D82](../../../agent/DECISIONS.md) shared feature-gated DTD parser, prolog a separate phase; [D83](../../../agent/DECISIONS.md) pluggable tag inference, well-formedness separate from validation; [D84](../../../agent/DECISIONS.md) emitter driven by the same config, parse -> model -> emit; [D85](../../../agent/DECISIONS.md) clause 12 out of scope; [D86](../../../agent/DECISIONS.md) code under `src/components/data/formats/sgml/` following the qor_jsondata pattern.

Config-subtree decisions this milestone inherits: config types are header-only inside the component; character classification is a code-to-class table over the figure 1 abstract classes; delimiter sets are stored as data and the trie is the scanner's job; `SGMLREF` and `XML_PROFILE` constants live in `config/profiles.h`, XML_PROFILE with all minimization off, case-sensitive, quantities at maxima.

Scanner-subtree decisions this milestone inherits: the scanner reads from a stack of input sources; contextual constraints needing DTD knowledge resolve through a pluggable hook whose default is lexical-only (accept) - exactly what this milestone consumes; NAMECASE normalization is applied at token emission with raw spans kept for the emitter's round-trip; one header per mode group under `scanner/`; the token vocabulary is `scanner/tokens.h`; lexical quantity limits are enforced by the scanner.

Prerequisites: the `DefineConcreteSyntaxConf` and `BuildModeDrivenScanner` subtrees are planned and must be executed (root Cursor 0 -> 3) before this milestone builds on them.

Sibling root items: Define the concrete-syntax config model (Refined); Build the mode-driven scanner (Refined); Build the entity resolver (replaces this milestone's inline predefined-entity subset with the general lexical mechanism); Build the DTD parser; Build the structure builder and validator (reuses this milestone's tree and stack, adds SGML tag inference); Build the emitter (consumes this milestone's tree).

Grammar source of truth: `test/data/sgml_grammar.md` - XML is a profile of the same productions under `XML_PROFILE`; the well-formedness rules exercised here are proper nesting, single root, unique attribute names, and reference legality without a DTD.

## Decisions

- [D79](../../../agent/DECISIONS.md), [D80](../../../agent/DECISIONS.md), [D81](../../../agent/DECISIONS.md), [D83](../../../agent/DECISIONS.md), [D84](../../../agent/DECISIONS.md), [D86](../../../agent/DECISIONS.md) apply unchanged.
- Local: the milestone is well-formedness only (D83) - no DTD, no validation, no tag inference; XML_PROFILE turns off all minimization, so every start/end tag is explicit and the stack never infers.
- Local: predefined-entity (`amp lt gt quot apos`) and character-reference resolution is done inline in the parser as the XML subset of D81 until the entity resolver (root item 4) lands; under XML_PROFILE any other general-entity reference is a well-formedness error.
- Local: the tree types (Document/Element/Attribute/Text/PI/Comment) are the shared document model the structure builder (root item 6) and emitter (root item 7) reuse - not a throwaway.
- Local: `<?xml ...?>` is recognized as the XML declaration and recorded on the Document node (version/encoding/standalone), not kept as a PI.
- Local: diagnostics are qor_error entries carrying byte offsets; the first error stops the parse - no error recovery in this milestone.
- Local: input arrives as code points decoded by `qor_unicodetextfilter` upstream (root decision); the XML declaration's `encoding` pseudo-attribute is recorded on the Document but not acted on in this effort.
- Executed: `XML_PROFILE` PIC is `?>` (not `>`) - the XML PI terminator; with PIC `>` the kernel left the trailing `?` inside the PI body. The config golden test and the scanner PI test were updated to match.
- Executed: the model's attribute type is `DocumentAttribute` - the scanner token payload already owns the name `Attribute` in the same namespace.
- Executed: diagnostics are a value (`Diagnostic { std::string Message; std::size_t Offset; }`) returned from the parser and the `parse()` entry point, not issued as qor_error flyers - `issue<>` escalates to `std::terminate` without a registered handler (D35), which would make the golden tests uncatchable. The offset is a code-point position from `Scanner::SourcePosition()` (input is already decoded), not a byte offset.
- Executed: the tree uses `std::shared_ptr<Element>` inside `Node` (recursive value tree; unique_ptr with forward declaration breaks on implicit-destructor instantiation).
- Executed: `parse()` is exported from `qor_sgml` with `qor_pp_module_interface(QOR_SGML)` (the json pattern); the golden test app still exercises the header-only `WellFormednessParser` directly and does not link the DLL.

## Define the document tree model

Create `src/components/data/formats/sgml/model/document.h`: the shared tree vocabulary - Document (optional XML declaration info: version/encoding/standalone, root element), Element {GI, attributes, children}, Attribute {name, normalized value, raw span}, Text, PI, Comment; header-only (D6), raw spans kept for the emitter's round-trip (D84). Stop condition: compiles inside `qor_sgml`.

## Resolve predefined entities and character references

Create `src/components/data/formats/sgml/parser/xmlrefs.h`: expand the five predefined entities and numeric character references (decimal and hex forms resolved through the syntax-reference character set) into text and attribute values; reject any other general-entity reference under XML_PROFILE as a well-formedness error. Standalone helper the parser calls; header-only. Stop condition: compiles inside `qor_sgml`.

## Implement the well-formedness stack parser

Create `src/components/data/formats/sgml/parser/wfparser.h`: a stack machine over the scanner's token stream - TagOpen pushes an Element, TagClose pops and must match the GI, Text/Ref flow through `xmlrefs` into Text nodes, attribute values normalized (NAMECASE already applied at emission; newline normalization and character references here), duplicate-attribute rejection, exactly one root element, content after the root is an error, PI/Comment attach to the current node, the `<x/>` empty-element spelling closes in place, `<?xml ...?>` at document start records the XML declaration. No DTD, no inference (D83). Stop condition: compiles inside `qor_sgml`.

## Wire the XML parse entry point

Extend `src/components/data/formats/sgml/sgml.cpp` and its public header: `parse(input, const ConcreteSyntax& cfg = XML_PROFILE)` returning a Document or qor_error diagnostics with byte offsets; chains scanner -> wfparser. One edit; stop condition: compiles and links into `qor_sgml`.

## Golden-test the XML milestone

Add `test/components/formats/sgml/xml_tests.cpp`, add it to the `QORTestSGML` sources in `test/components/formats/sgml/CMakeLists.txt`, and call it from `test/components/formats/sgml/main.cpp` (the app the config subtree creates): assert trees for nested elements, literal-valued attributes, CDATA marked sections, comments, PIs, predefined entities, decimal and hex character references, an XML declaration, empty-element tags; assert errors for mismatched end tags, multiple roots, duplicate attributes, non-predefined entity references, unterminated constructs; run the app. Stop condition: QORTestSGML exits 0.
