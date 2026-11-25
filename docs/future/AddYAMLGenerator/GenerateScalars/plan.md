---
Type: Plan
Title: "Generate scalars"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Add the _true state
    Status: Atomic
    Content:
  - Title: Add the _false state
    Status: Atomic
    Content:
  - Title: Add the _number state
    Status: Atomic
    Content:
  - Title: Add the _string state
    Status: Atomic
    Content:
  - Title: Add the _blockscalar state
    Status: Atomic
    Content:
  - Title: Add the _value dispatcher
    Status: Atomic
    Content:
  - Title: Run the stage gate
    Status: Atomic
    Content:
---

## Goal

Write the scalar half of the YAML generator: the model-driven states for `true`/`false`, numbers, and strings in every recorded `ScalarStyle`, plus the `_value` dispatcher that routes a `Value` to the right state.

## Resume

Complete: all 7 items closed. Gate run 25 Nov 2026: `qor_yaml.dll` and `QORTestYAMLGenerator.exe` build clean in `build/` (CMake reconfigure needed after the CMakeLists edit), exe run from its build directory prints `[OK](24/24)` + exit 0. `_true`/`_false` mirror `_null`; `_number` is `std::to_chars` shortest round-trip with non-finite FAILURE; `_string` honours single/double_/plain with the plain-safety fallback to double_ (the guard mirrors `YamlEnv::ResolveScalar` so a quoted fallback keeps the string type); `_blockscalar` reproduces literal/folded per G8 with the indent parameter defaulting to 2 (the collections increment passes the carried indent); `_value` routes by type and style, rejecting collections until the next increment. Next increment: `../GenerateCollections/plan.md`.

## Context

Root goal: add a generator to the YAML library that writes a parsed `model::yaml` tree back out as YAML, staged so each increment builds and produces output, validated by a full parse -> write -> parse -> compare round trip.

Locked decisions (root): G1 states live in `qor_yaml` under `generator/states/`, namespace `qor::protocols::generator::yaml`. G2 `GeneratorState` subclasses driven by `Generator`, octets into the `Context`. G3 fidelity is model-driven: re-emit the recorded `ScalarStyle` (plain/single/double_/literal/folded). G4 numbers via `std::to_chars` shortest round-trip, non-finite rejected. G5 tests live in `QORTestYAMLGenerator`, green = `[OK](n/n)` + exit 0. G7 equality tolerates plain-vs-quoted style changes forced by the plain-safety fallback. G8 `_blockscalar` reproduces literal and folded exactly.

Sibling plans: Scaffold the generator (done first: `_null`, the exe, the gate), Generate collections, Generate the document layer, Model equality comparison, Verify the round trip.

Model facts: `String::GetValue()` returns `std::string`; `Number::GetValue()` returns `double`; `ValueModel::GetStyle()` returns the recorded `ScalarStyle`; `Value::GetType()` dispatches. The parser records the style so a round trip can re-emit it the same way.

## Add the _true state

Create `generator/states/_true.{h,cpp}` writing `true`, shaped exactly like the scaffold's `_null`. Add the buffer case to `test_yamlgenerator.cpp`.

## Add the _false state

Create `generator/states/_false.{h,cpp}` writing `false`, shaped exactly like the scaffold's `_null`. Add the buffer case to `test_yamlgenerator.cpp`.

## Add the _number state

Create `generator/states/_number.{h,cpp}`: takes the model `Number*`, formats with `std::to_chars` shortest round-trip (the JSON `_number` precedent), rejects non-finite values through the generator failure path. Cases: integer-valued double, decimal, exponent, negative, and a non-finite rejection.

## Add the _string state

Create `generator/states/_string.{h,cpp}`: takes the model `String*` and its recorded style. `single` emits `'...'` with `''` doubling; `double_` emits `"..."` with YAML double-quote escapes (`\"`, `\\`, `\n`, `\t`, `\uXXXX`); `plain` emits bare text when it is safe (no indicator/leading-space/trailing-space/`: `/` #` hazards and no collision with null/bool/number resolution) and falls back to a quoted form when it is not - a forced style change there is tolerated downstream by G7. Cases per style plus the plain-safety fallbacks.

## Add the _blockscalar state

Create `generator/states/_blockscalar.{h,cpp}`: emits `literal` (`|`) and `folded` (`>`) scalars reproducing the exact stored string per G8 - chomping derived from the trailing newlines (none = strip, one = clip, more = keep), folded reconstructed with a blank line per stored newline (the model holds the post-fold string), and an explicit indentation indicator when the content starts with a space. Cases: literal with trailing newline, literal stripped, folded content with an internal line break, folded content starting with a space.

## Add the _value dispatcher

Create `generator/states/_value.{h,cpp}`: takes a `Value*`, reads `GetType()`, and pushes the state that writes that value (`_null`/`_true`/`_false`/`_number`/`_string`/`_blockscalar`; collections hook in from the next increment). Cases: each scalar type routed through `_value` rather than the leaf state directly.

## Run the stage gate

Rebuild `qor_yaml` and `QORTestYAMLGenerator`, run the exe from its build directory: all cases `[OK](n/n)` + exit 0, and update `generator/status.md` with what is verified.
