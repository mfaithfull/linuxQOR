---
Type: Plan
Title: "Build the structure builder and validator"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Implement the tag inference module
    Status: Done
    Content:
  - Title: Implement the SGML structure builder
    Status: Done
    Content:
  - Title: Repoint the XML parser at the builder
    Status: Done
    Content:
  - Title: Implement the content model matcher
    Status: Done
    Content:
  - Title: Implement the validity checker
    Status: Done
    Content:
  - Title: Wire the SGML parse entry point
    Status: Done
    Content:
  - Title: Golden-test the structure builder and validator
    Status: Done
    Content:
---

## Goal

L4+L5: stack-based tree construction over the full SGML token stream with a pluggable tag-inference module (OMITTAG implicit start/end tags from content models, net-enabling tags, empty tags) that is exactly what an HTML parser needs, plus a content-model and attribute validator - well-formedness kept separate from validity (D83).

## Context

Parent goal: a qor_sgml library that parses and generates SGML (ISO 8879:1986) as a configurable markup kernel, with XML and HTML as fixed profiles of the same engine.

Parent locked decisions: [D79](../../../agent/DECISIONS.md) one configurable kernel, XML/HTML are profiles; [D80](../../../agent/DECISIONS.md) scanner is a mode-driven automaton built from the config, emitting structured tokens; [D81](../../../agent/DECISIONS.md) entity expansion is lexical, content-level splices into the scanner; [D82](../../../agent/DECISIONS.md) shared feature-gated DTD parser, prolog a separate phase; [D83](../../../agent/DECISIONS.md) pluggable tag inference, well-formedness separate from validation; [D84](../../../agent/DECISIONS.md) emitter driven by the same config; [D85](../../../agent/DECISIONS.md) clause 12 out of scope; [D86](../../../agent/DECISIONS.md) code under `src/components/data/formats/sgml/` following the qor_jsondata pattern.

Config-subtree decisions this node inherits: config types are header-only inside the component; `SGMLREF` and `XML_PROFILE` constants live in `config/profiles.h`; feature flags (MINIMIZE OMITTAG/SHORTTAG/DATATAG/RANK/NAMECASE/CONCUR/SUBDOC/FORMAL) in `config/features.h`; figure 5 capacities and figure 6 quantities in `config/quantities.h`; the SGML declaration parser [171]-[199] is out of scope for the config node - the config is constructed programmatically, and no root item owns the declaration parser, so this node's entry point takes a `ConcreteSyntax` built by the caller (SGMLREF), exactly as `parse_dtd` does.

Scanner-subtree decisions this node inherits: the token vocabulary in `scanner/tokens.h` (TagOpen, TagClose, EmptyTag, NetTag, Attribute, Ref, DeclOpen/DeclClose, PI, marked sections); contextual constraints needing DTD knowledge (ELEM for NET, NMS for declared names) resolve through the scanner's pluggable constraint hook - the DTD model feeds it, and this node supplies the DTD-aware hook; NAMECASE GENERAL normalization is already applied at token emission, raw spans stay available for the emitter (D84).

XML-milestone decisions this node inherits: `model/document.h` is the shared tree (Document/Element/Attribute/Text/PI/Comment) this builder reuses; `parser/wfparser.h` is the stack machine this node generalizes; diagnostics are qor_error entries carrying byte offsets, first error stops.

DTD-parser decisions this node inherits: `dtd/dtdmodel.h` holds ElementDecl (element type, omitted tag minimization [122]-[124], declared content or content-model tree, exceptions), AttributeDecl (declared value type, default value), the content-model node tree, and the Dtd aggregate keyed by NAMECASE GENERAL-normalized names; the prolog phase ends at the close of the base DOCTYPE, leaving content to this builder (D82); content models are stored as syntax trees - compiling groups into matchers is this node's job.

Entity-resolver decisions this node inherits: content-level expansion splices into the scanner's source stack (D81), so the builder consumes the post-expansion token stream and never sees entity references as structure; SDATA text arrives as plain text; NDATA entities are surfaced, never expanded.

Sibling root items: Define the concrete-syntax config model (Refined); Build the mode-driven scanner (Refined); Reach the XML profile milestone (Refined - this node reuses its tree and stack); Build the entity resolver (Refined); Build the DTD parser (Refined - this node consumes its DTD model); Build the emitter (consumes this node's tree and the validator's minimization inputs).

Grammar source of truth: `test/data/sgml_grammar.md` - [10]-[27] document instance set, element, start-tag/end-tag variants (minimized: empty/unclosed/net-enabling [15]-[23]), content; [122]-[124] omitted tag minimization; [125] declared content; [126]-[132] content models, model groups, connectors, occurrence indicators; [138]-[140] exclusions/inclusions; [145]-[147] declared value types and default values for attribute validity; figure 5 capacities (TAGLVL, ATT, ATTC); semantic constraints 4 (tag omission requires OMITTAG YES plus per-element O/-; EMPTY or explicit content reference must omit the end-tag), 5 (minimized tags require SHORTTAG YES; empty/net tags only in the base document instance), 6 (attribute validity from the associated ATTLIST), 7 (quantities/capacities are conformance errors), 8 (a GI is valid only if declared and named in the containing content model or an applicable inclusion); SHORTTAG/OMITTAG feature flags [196].

## Decisions

- [D79](../../../agent/DECISIONS.md), [D80](../../../agent/DECISIONS.md), [D82](../../../agent/DECISIONS.md), [D83](../../../agent/DECISIONS.md), [D86](../../../agent/DECISIONS.md) apply unchanged.
- Local: the structure builder generalizes the XML milestone's `parser/wfparser.h` stack machine; the XML entry point is repointed at the builder with a null inference policy and validation off, and `wfparser.h` is deleted - one stack machine, not two (mirrors the resolver's repoint of `xmlrefs.h`).
- Local: tag inference is a pluggable policy interface (D83): the builder consults it with the open-element stack, the Dtd, and the next token, and the policy returns the implicit start/end tags to insert; the null policy never infers (XML_PROFILE turns off all minimization); the OMITTAG engine is the SGML policy and is the module an HTML parser reuses.
- Local: inference is computed from the DTD - implicit start tags from the enclosing content model's element tokens plus start-tag minimization O ([122]-[123], constraint 4), implicit end tags from end-tag minimization O ([122]-[124]) and the following element's content model; a net-enabling start tag [18] arms the next NetTag [23] as the pending element's end tag; SHORTTAG gates minimized spellings, OMITTAG gates omission (constraints 4-5).
- Local: content-model matching compiles each ElementDecl's model group [126]-[132] into a regex-like matcher over the element's child GI sequence (and/or/seq connectors, opt/plus/rep occurrence indicators, ANY, PCDATA), with exclusions/inclusions [138]-[140] applied to descendant matching - per-element matching, not one global regex.
- Local: data tag group pattern matching [133]-[137] is deferred - DATATAG is NO in both built-in profiles; data tags arriving as tokens attach to the tree but are not matched against data tag patterns.
- Local: validation is a separate pass over the built tree (D83), after well-formedness; qor_error with byte offsets, first validity error reported; well-formedness errors still stop the build.
- Local: the SGML declaration parser [171]-[199] remains unowned by any root item; this node does not add one - the entry point takes a programmatically constructed `ConcreteSyntax` (SGMLREF) as `parse_dtd` does.

## Implement the tag inference module

Create `src/components/data/formats/sgml/structure/inference.h`: the pluggable inference interface (D83) plus the SGML OMITTAG engine - a policy the builder consults with the open-element stack, the Dtd, and the next token, returning the implicit start/end tags to insert; implicit start tags inferred from the enclosing content model's element tokens plus start-tag minimization O ([122]-[123], constraint 4), implicit end tags from end-tag minimization O ([122]-[124]) and the following element's content model; a net-enabling start tag [18] arms the next NetTag [23] as the pending element's end tag; empty start tag [16] closes in place; SHORTTAG gates minimized spellings, OMITTAG gates omission; a null policy that never infers is the XML/HTML-profile default. Header-only. Stop condition: compiles inside `qor_sgml`.

## Implement the SGML structure builder

Create `src/components/data/formats/sgml/structure/builder.h`: the generalized stack machine over the scanner's post-expansion token stream - builds `model/document.h` nodes; consumes TagOpen/TagClose/EmptyTag/NetTag including the minimized spellings [15]-[23] under SHORTTAG; consults the inference policy for OMITTAG omissions; declared content CDATA/RCDATA/EMPTY [125] attaches content as text or no children; attributes attached with normalized names plus raw spans; marked sections, PIs, and comments attach to the current node; enforces TAGLVL (figure 6) and exactly one root; supplies the DTD-aware ELEM constraint hook the scanner's NET recognition queries. Header-only. Stop condition: compiles inside `qor_sgml`.

## Repoint the XML parser at the builder

Edit `src/components/data/formats/sgml/sgml.cpp` and its public header: `parse()` routes through the builder with the null inference policy and validation off (XML_PROFILE turns off all minimization, so the stack never infers), and delete `parser/wfparser.h`. Stop condition: the XML milestone's golden tests still pass - QORTestSGML exits 0.

## Implement the content model matcher

Create `src/components/data/formats/sgml/validate/contentmodel.h`: compile an ElementDecl's content model [126]-[132] into a matcher over the element's child GI sequence - model groups with and/or/seq connectors and opt/plus/rep occurrence indicators as regex-like matchers, ANY, PCDATA primitives, element tokens with their own occurrence indicators; exclusions/inclusions [138]-[140] applied to descendant matching; data tag group patterns [133]-[137] are not matched (deferred). Header-only. Stop condition: compiles inside `qor_sgml`.

## Implement the validity checker

Create `src/components/data/formats/sgml/validate/validity.h`: a separate pass over the built tree against the Dtd (D83) - every GI declared and permitted by the parent's content model or an applicable inclusion (constraint 8); attribute validity from the ATTLIST associated with the element type (constraint 6): no attributes when no ATTLIST is associated, declared value type conformance (NAME token/list, NUMBER token/list, ID/IDREF/IDREFS with ID uniqueness, NOTATION against declared notations), defaults FIXED/REQUIRED/CURRENT/IMPLIED applied and enforced, NAMECASE GENERAL folding; quantity/capacity limits are enforced upstream (scanner quantities, DTD parser capacities, builder TAGLVL) and are not re-checked here. Header-only. Stop condition: compiles inside `qor_sgml`.

## Wire the SGML parse entry point

Extend `src/components/data/formats/sgml/sgml.cpp` and its public header: `parse_sgml(input, const ConcreteSyntax& cfg, bool validate)` chaining scanner (seeded with the DTD-aware ELEM hook) -> prolog/DTD parser -> structure builder with the OMITTAG inference policy -> optional validity pass, returning a Document with the Dtd attached, or qor_error diagnostics with byte offsets; the config is constructed programmatically (SGMLREF) - the SGML declaration parser stays out of scope. One edit; stop condition: compiles and links into `qor_sgml`.

## Golden-test the structure builder and validator

Create `test/components/formats/sgml/structure_tests.cpp`, add it to the `QORTestSGML` sources in `test/components/formats/sgml/CMakeLists.txt`, and call it from `test/components/formats/sgml/main.cpp` (the app the config subtree creates), seeding the Dtd and entity tables programmatically: assert trees for OMITTAG-omitted start and end tags, a net-enabling start tag closed by a null end tag, an empty start tag, CDATA/RCDATA/EMPTY declared content, a content-model match over seq/or/and with occurrence indicators, exclusions and inclusions; assert validity errors for an undeclared GI, an attribute with no associated ATTLIST, a missing REQUIRED default, a FIXED value mismatch, a duplicate ID, and a builder TAGLVL overflow; assert the XML milestone suite still passes through the repointed builder; run the app. Stop condition: QORTestSGML exits 0.

## Resume

Cursor 7 - item 7 executed: `structure/inference.h` (pluggable policy, OMITTAG inference), `structure/builder.h` (generalized stack machine, DTD-aware hook, declared content, TAGLVL, OMITTAG implicit closes), `validate/contentmodel.h` (owning content-model matcher with transactional Or matching), `validate/validity.h` (separate validity pass), `sgml.h/.cpp` `parse_sgml()` entry point, `parser/wfparser.h` deleted, XML/entity tests repointed to `StructureBuilder`, and `structure_tests.cpp` golden tests added. QORTestSGML exits 0 with 81/81 tests passing.
