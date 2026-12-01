---
Type: Plan
Title: "Define the lexical config types"
Parent: ../plan.md
Level: 2
Cursor: 0
Items:
  - Title: Write config/charclasses.h
    Status: Atomic
    Content:
  - Title: Write config/delimiters.h
    Status: Atomic
    Content:
  - Title: Write config/naming.h
    Status: Atomic
    Content:
---

## Goal

The lexical half of the concrete-syntax config: character-class tables, general + shortref delimiter sets, and naming rules - each one header, each readable by the scanner and the emitter.

## Context

Parent goal: a concrete-syntax config object every qor_sgml layer reads - character classes, delimiter sets, naming rules, quantities/capacities, feature flags - plus the built-in XML profile constant and the figure 7 reference concrete syntax as the golden test config.

Parent locked decisions: D79/D80/D86 apply; delimiter sets are stored as data (role, string, mode, constraint) and the trie is the scanner's job; character classification is a code-to-class table built from DESCSET, with figure 1 abstract classes as the scanner vocabulary; config types are header-only inside the component.

Sibling items in the parent plan: Scaffold the qor_sgml component to a green build; Define the limits and features config; Assemble the ConcreteSyntax config object; Define the XML, HTML and SGMLREF profile constants; Golden-test the config.

Grammar source of truth: `test/data/sgml_grammar.md` - figures 1-2 (character classes), figure 3 (general delimiters with modes and contextual constraints GI/ELEM/NMS/DCL/CREF/MSE), figure 4 (shortrefs), [184]-[189], [193].

## Write config/charclasses.h

Create `src/components/data/formats/sgml/config/charclasses.h`: the figure 1 abstract class enum (Digit, E, LCLetter, Special, UCLetter, plus the figure 2 concrete classes: DATACHAR, DELMCHAR, FUNCHAR, LCNMCHAR, LCNMSTRT, MSICHAR, MSOCHAR, MSSCHAR, RE, RS, SEPCHAR, SPACE, UCNMCHAR, UCNMSTRT), a shunned-character set ([184]), and a `CharacterSetMap` type expressing the DESCSET mapping ([175]-[176]) from code numbers to abstract classes. Keyed by code point: input arrives already decoded to code points by `qor_unicodetextfilter`; DESCSET covers 0-127 and the table type must accommodate higher code points (profiles extend it, e.g. XML >=128 DATACHAR). Header-only, no CMakeLists. Stop condition: compiles inside `qor_sgml`.

## Write config/delimiters.h

Create `src/components/data/formats/sgml/config/delimiters.h`: the role enum for every figure 3 role (AND, COM, CRO, DSC, DSO, DTGC, DTGO, ERO, ETAGO, GRPC, GRPO, LIT, LITA, MDC, MDO, MINUS, MSC, NET, OPT, OR, PERO, PIC, PIO, PLUS, REFC, REP, RNI, SEQ, STAGO, TAGC, VI), the shortref delimiter roles of [191] (SRSC, SRSTC, SRETC, SRCB, SRNB, SRRO, SRRC, SRE, SRS, SRDNM, SRNAME - figure 4 lists the SGMLREF strings without role names; map them per ISO 8879 13.3 and record the mapping in the header), the recognition-mode enum (CON, CXT, DS, GRP, LIT, MD, PI, REF, TAG), the contextual-constraint enum (GI, ELEM, NMS, DCL, CREF, MSE), a `Delimiter` entry {role, string, mode, constraint}, and the general + shortref set containers ([190]-[192], figure 4). Data only - no trie. Stop condition: compiles inside `qor_sgml`.

## Write config/naming.h

Create `src/components/data/formats/sgml/config/naming.h`: the [189] naming rules (LCNMSTRT, UCNMSTRT, LCNMCHAR, UCNMCHAR as character-range sets), the NAMECASE GENERAL/ENTITY flags, and the [193] reserved-name use list. Stop condition: compiles inside `qor_sgml`.
