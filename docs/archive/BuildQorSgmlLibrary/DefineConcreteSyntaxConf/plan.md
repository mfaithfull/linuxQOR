---
Type: Plan
Title: "Define the concrete-syntax config model"
Parent: ../plan.md
Level: 1
Cursor: 6
Items:
  - Title: Scaffold the qor_sgml component to a green build
    Status: Done
    Content:
  - Title: Define the lexical config types
    Status: Done
    Content: ./DefineLexicalConfigTypes/plan.md
  - Title: Define the limits and features config
    Status: Done
    Content: ./DefineLimitsAndFeaturesC/plan.md
  - Title: Assemble the ConcreteSyntax config object
    Status: Done
    Content:
  - Title: Define the XML, HTML and SGMLREF profile constants
    Status: Done
    Content:
  - Title: Golden-test the config
    Status: Done
    Content: ./GoldenTestConfig/plan.md
---

## Goal

A concrete-syntax config object every qor_sgml layer reads - character classes, delimiter sets, naming rules, quantities/capacities, feature flags - plus the built-in XML and HTML profile constants and the figure 7 reference concrete syntax as the golden test config.

## Context

Parent goal: a qor_sgml library that parses and generates SGML (ISO 8879:1986) as a configurable markup kernel, with XML and HTML as fixed profiles of the same engine.

Parent locked decisions: [D79](../../../agent/DECISIONS.md) one configurable kernel, XML/HTML are profiles; [D80](../../../agent/DECISIONS.md) scanner is a mode-driven automaton built from the config; [D81](../../../agent/DECISIONS.md) entity expansion is lexical; [D82](../../../agent/DECISIONS.md) shared feature-gated DTD parser; [D83](../../../agent/DECISIONS.md) pluggable tag inference; [D84](../../../agent/DECISIONS.md) emitter driven by the same config; [D85](../../../agent/DECISIONS.md) clause 12 out of scope; [D86](../../../agent/DECISIONS.md) code lives under `src/components/data/formats/sgml/` following the qor_jsondata pattern.

Sibling root items: Build the mode-driven scanner; Reach the XML profile milestone; Build the entity resolver; Build the DTD parser; Build the structure builder and validator; Build the emitter.

Grammar source of truth: `test/data/sgml_grammar.md` - character classes figures 1-2, general delimiter set figure 3 (roles, strings, modes, contextual constraints), shortrefs figure 4, reference concrete syntax figure 7, capacity set figure 5, quantity set figure 6, SGML declaration productions [171]-[199], semantic constraints list.

## Decisions

- [D79](../../../agent/DECISIONS.md), [D80](../../../agent/DECISIONS.md), [D86](../../../agent/DECISIONS.md) apply unchanged; the config is the single artifact D79's kernel and D80's automaton are built from.
- Local: config types are header-only inside the component (no `CMakeLists.txt` under `config/`, per the D6 rule); the `qor_sgml` SHARED target exists for the later parser layers and carries a minimal translation unit now.
- Local: delimiter sets are stored as data (role, string, recognition mode, contextual constraint); building the delimiter trie is the scanner's job (D80), not the config's.
- Local: character classification is a code-to-class table built from the DESCSET mapping (figure 2 over figure 1); the abstract classes of figure 1 are the vocabulary the scanner consumes.
- Local: the XML profile sets quantities/capacities to `INT32_MAX` (XML imposes no SGML quantities), fixed XML delimiters, all minimization off, NAMECASE GENERAL NO + ENTITY NO.
- Local: `HTML_PROFILE` = SGMLREF delimiters/quantities with NAMECASE GENERAL YES, SHORTTAG YES, OMITTAG YES (DATATAG/RANK NO) - the tag-soup shape the emitter tests use; no milestone consumes it yet.
- Local: input bytes are decoded to code points by the existing `qor_unicodetextfilter` (`src/components/data/pipeline/filters/unicodetextfilter`) before the scanner; class tables are keyed by code point, DESCSET covers 0-127, and the profile constants extend the tables (XML: >=128 DATACHAR, names ASCII).
- Local: every new `src/` file carries the component's license header and the `// doc: docs/src/<path>/<name>.md` link line per AGENTS.md.
- Local: parsing the SGML declaration [171]-[199] into this config is out of scope for this node; the config is constructed programmatically. The declaration parser belongs to a later layer.
- Local: `ConcreteSyntax::Validate()` deviates from the drafted collision rules - SGMLREF itself has same-mode same-string delimiter pairs (DSC/DTGC `]`, DSO/DTGO `[` GRP) and a shortref colliding with LIT (`"`), resolved by grammar context (semantic constraint 1), so a config-time string-collision check would reject the reference syntax. Validate() instead checks: no duplicate delimiter roles, shortref strings non-empty and unique, all quantities/capacities positive. NAMECASE GENERAL/ENTITY are independent flags (no ISO constraint found tying them).
- Local: `CharClass` is a bitmask enum (an `E` is also a letter; `-`/`.` are both LCNMCHAR and UCNMCHAR); naming classes (LCNM*/UCNM*) are NOT in the DESCSET map - the map carries figure 1 classes plus RE/RS/SPACE/SEPCHAR function additions, and `NamingRules` range sets hold only the extra `-`/`.` members of LCNMCHAR/UCNMCHAR for SGMLREF.
- Local: the golden test app (`QORTestSGML`) does not link `qor_sgml` - the config is header-only (D6) and the DLL has no exported symbols yet; it links only the runtime libraries the test app needs.

## Scaffold the qor_sgml component to a green build

Create `src/components/data/formats/sgml/CMakeLists.txt` defining `qor_sgml` as a SHARED library (mirror `json/CMakeLists.txt`: `updatebuildnumber.cmake`, `flags.cmake`, version defines; link only what a config-only build needs, e.g. `qor_module qor_error qor_log`), a minimal `sgml.cpp` translation unit, the public header `sgml.h` that the later entry-point items extend, and `purpose.md` for the component. Add `add_subdirectory(sgml)` to `src/components/data/formats/CMakeLists.txt`. Stop condition: the target configures and builds green.

## Define the lexical config types

See [DefineLexicalConfigTypes/plan.md](./DefineLexicalConfigTypes/plan.md): `config/charclasses.h` (figures 1-2, SHUNCHAR, DESCSET mapping), `config/delimiters.h` (figure 3 roles/modes/constraints, figure 4 shortrefs), `config/naming.h` ([189] naming rules, NAMECASE, [193] reserved names).

## Define the limits and features config

See [DefineLimitsAndFeaturesC/plan.md](./DefineLimitsAndFeaturesC/plan.md): `config/quantities.h` (figure 6 quantities, figure 5 capacities, SGMLREF defaults) and `config/features.h` ([195]-[198] MINIMIZE/LINK/OTHER flags).

## Assemble the ConcreteSyntax config object

Write `src/components/data/formats/sgml/config/concretesyntax.h`: the aggregate `ConcreteSyntax` struct every layer reads - shunned characters, syntax-reference character set, function characters (RE/RS/SPACE/SEP + added), naming rules, general + shortref delimiter sets, reserved names, quantity set, capacity set, feature use, scope ([181]), appinfo ([199]) - mirroring [182]+[195]. Include a `validate()` pass for the semantic constraints expressible at config time: no two general delimiters collide in the same mode without distinct constraints, every shortref string is non-empty and does not collide with a general delimiter string, NAMECASE flags consistent. One file; stop condition: it compiles as part of `qor_sgml`.

## Define the XML, HTML and SGMLREF profile constants

Write `src/components/data/formats/sgml/config/profiles.h`: `inline constexpr ConcreteSyntax SGMLREF` assembled from figure 7 plus figure 5/6 defaults (the golden config), `inline constexpr ConcreteSyntax XML_PROFILE` per the locked decision (fixed XML delimiters `<? </ <!-- --> <![CDATA[ ]]> <? > & " ' = /`, minimization all off, case-sensitive, quantities/capacities at `INT32_MAX`, class table extended so code points >=128 are DATACHAR and names stay ASCII), and `inline constexpr ConcreteSyntax HTML_PROFILE` (SGMLREF delimiters/quantities, NAMECASE GENERAL YES, SHORTTAG YES, OMITTAG YES). One file; stop condition: it compiles and all three constants are usable in constant expressions.

## Golden-test the config

See [GoldenTestConfig/plan.md](./GoldenTestConfig/plan.md): a `test/components/formats/sgml/` test app asserting SGMLREF entry-for-entry against figures 2-7 and the XML profile invariants, mirroring the json test app.
