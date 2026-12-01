---
Type: Plan
Title: "Define the limits and features config"
Parent: ../plan.md
Level: 2
Cursor: 0
Items:
  - Title: Write config/quantities.h
    Status: Atomic
    Content:
  - Title: Write config/features.h
    Status: Atomic
    Content:
---

## Goal

The numeric and feature half of the concrete-syntax config: quantity/capacity sets with SGMLREF defaults, and the feature-use flags.

## Context

Parent goal: a concrete-syntax config object every qor_sgml layer reads - character classes, delimiter sets, naming rules, quantities/capacities, feature flags - plus the built-in XML profile constant and the figure 7 reference concrete syntax as the golden test config.

Parent locked decisions: D79/D80/D86 apply; the XML profile sets quantities/capacities to implementation maxima; config types are header-only inside the component.

Sibling items in the parent plan: Scaffold the qor_sgml component to a green build; Define the lexical config types; Assemble the ConcreteSyntax config object; Define the XML, HTML and SGMLREF profile constants; Golden-test the config.

Grammar source of truth: `test/data/sgml_grammar.md` - figure 5 (capacity set, all 35000), figure 6 (quantity set with values and limits), [180] capacity set, [194] quantity set, [195]-[198] feature use.

## Write config/quantities.h

Create `src/components/data/formats/sgml/config/quantities.h`: the quantity enum (ATTCNT, ATTSPLEN, BSEQLEN, DTAGLEN, DTEMPLEN, ENTLVL, GRPCNT, GRPGTCNT, GRPLVL, LITLEN, NAMELEN, NORMSEP, PILEN, TAGLEN, TAGLVL) with the figure 6 SGMLREF values, and the capacity enum (TOTALCAP, ENTCAP, ENTCHCAP, ELEMCAP, GRPCAP, EXGRPCAP, EXNMCAP, ATTCAP, ATTCHCAP, AVGRPCAP, NOTCAP, NOTCHCAP, IDCAP, IDREFCAP, MAPCAP, LKSETCAP, LKNMCAP) at 35000, as enum-keyed default tables ([180], [194]). The profile constants override these to `INT32_MAX` for XML_PROFILE. Stop condition: compiles inside `qor_sgml`.

## Write config/features.h

Create `src/components/data/formats/sgml/config/features.h`: the [195]-[198] feature-use flags - MINIMIZE (DATATAG, OMITTAG, RANK, SHORTTAG), LINK (SIMPLE, IMPLICIT, EXPLICIT with optional max-link-types count), OTHER (CONCUR, SUBDOC with optional counts, FORMAL) - as a flag struct with SGMLREF defaults (all NO except SHORTTAG YES, per figure 8). Stop condition: compiles inside `qor_sgml`.
