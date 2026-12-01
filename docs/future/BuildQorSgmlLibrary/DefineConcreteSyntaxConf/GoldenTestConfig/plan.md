---
Type: Plan
Title: "Golden-test the config"
Parent: ../plan.md
Level: 2
Cursor: 0
Items:
  - Title: Write test/components/formats/sgml/CMakeLists.txt
    Status: Atomic
    Content:
  - Title: Wire the sgml test app into the formats test tree
    Status: Atomic
    Content:
  - Title: Write test/components/formats/sgml/main.cpp and run it
    Status: Atomic
    Content:
---

## Goal

A test app that pins the config model to the standard: SGMLREF asserted entry-for-entry against figures 2-7, and the XML profile's invariants checked.

## Context

Parent goal: a concrete-syntax config object every qor_sgml layer reads - character classes, delimiter sets, naming rules, quantities/capacities, feature flags - plus the built-in XML profile constant and the figure 7 reference concrete syntax as the golden test config.

Parent locked decisions: D79/D80/D86 apply; SGMLREF (figure 7 + figures 5/6 defaults) is the golden config; the XML profile is fixed delimiters, minimization off, case-sensitive, quantities at maxima; no ctest (D8) - the test app is a standalone executable like QORTestJSON.

Sibling items in the parent plan: Scaffold the qor_sgml component to a green build; Define the lexical config types; Define the limits and features config; Assemble the ConcreteSyntax config object; Define the XML, HTML and SGMLREF profile constants.

Test pattern: `test/components/formats/json/` - a `CMakeLists.txt` defining an executable, `main.cpp` as the test entry, wired by `add_subdirectory` in `test/components/formats/CMakeLists.txt`.

## Write test/components/formats/sgml/CMakeLists.txt

Create `test/components/formats/sgml/CMakeLists.txt` mirroring the json test app: `set(target QORTestSGML)`, `add_executable(${target} main.cpp)`, the flags/updatebuildnumber includes, and link `qor_sgml` plus the module/error/log set the test harness needs, with the Linux/Windows link blocks and the WIN32 DLL-copy post-build step as in the json test. Later milestone items append their `*_tests.cpp` to this target's sources. Stop condition: the target builds.

## Wire the sgml test app into the formats test tree

Edit `test/components/formats/CMakeLists.txt`: add `add_subdirectory(sgml)` after `add_subdirectory(json)`. One edit; stop condition: CMake configures.

## Write test/components/formats/sgml/main.cpp and run it

Create `test/components/formats/sgml/main.cpp`: assert SGMLREF against the grammar tables entry-for-entry - figure 2 class memberships, all 31 figure 3 delimiter roles (string, mode, constraint), figure 4 shortref set, figure 5 capacities at 35000, figure 6 quantities, figure 7 NAMING/NAMECASE/DELIM/NAMES/QUANTITY clauses; assert the XML profile invariants (fixed delimiters, all minimization NO, NAMECASE both NO, quantities at maxima); run the executable and require a clean exit. Stop condition: QORTestSGML exits 0.
