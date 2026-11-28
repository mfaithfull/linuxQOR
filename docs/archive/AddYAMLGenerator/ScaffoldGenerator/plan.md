---
Type: Plan
Title: "Scaffold the generator"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Write purpose and status docs
    Status: Atomic
    Content:
  - Title: Declare the state cluster
    Status: Atomic
    Content:
  - Title: Implement the _null state
    Status: Atomic
    Content:
  - Title: Wire the library build
    Status: Atomic
    Content:
  - Title: Create the test exe target
    Status: Atomic
    Content:
  - Title: Register the test subdirectory
    Status: Atomic
    Content:
  - Title: First test and gate run
    Status: Atomic
    Content:
---

## Goal

Stand up `src/components/protocols/yaml/generator/` and the `QORTestYAMLGenerator` exe so one trivial state (`_null`) is proven end-to-end into a buffer, and the stage gate - `qor_yaml` builds cleanly, the test exe builds and runs producing output - holds from here on.

## Resume

Complete: all 7 items closed. Gate run 25 Nov 2026: `qor_yaml.dll` and `QORTestYAMLGenerator.exe` build clean in `build/`, exe run from its build directory prints `[OK](1/1)` + exit 0. Next increment: `../GenerateScalars/plan.md`.

## Context

Root goal: add a generator to the YAML library that writes a parsed `model::yaml` tree back out as YAML, staged so each increment builds and produces output, validated by a full parse -> write -> parse -> compare round trip.

Locked decisions (root): G1 generator lives in `qor_yaml` at `src/components/protocols/yaml/generator/`, namespace `qor::protocols::generator::yaml`, `qor_yaml` gains a `qor_generator` link. G2 states are `qor::components::generator::GeneratorState` subclasses driven by `qor::components::generator::Generator`, octets into the generator `Context`, file output via `GeneratorSource` + `FileConnector`. G3 fidelity is model-driven. G4 numbers via `std::to_chars`. G5 test exe `QORTestYAMLGenerator` in `test/components/protocols/yaml/generator/`, green = `[OK](n/n)` + exit 0 from its build dir, no ctest (D8). G6 round trip over the `test/data/yaml_*.yaml` corpus.

Sibling plans: Generate scalars, Generate collections, Generate the document layer, Model equality comparison, Verify the round trip.

Precedent to read first: `src/components/data/formats/json/generator/` (purpose.md, generator.h, states/), `test/components/formats/json/generator/` (CMakeLists.txt, main.cpp, test_jsongenerator.cpp), `test/components/formats/json/jsonwriter.h`.

## Write purpose and status docs

Create `src/components/protocols/yaml/generator/purpose.md`: the writing half of the YAML format mirroring `parser/`, the state-cluster approach per G2, and the YAML production sketch (`stream = document+`, `document = directives? markers? node`, `node = scalar / sequence / mapping` with properties). Create `status.md` recording the increment state as work lands.

## Declare the state cluster

Create `src/components/protocols/yaml/generator/generator.h`: license header, `QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_GENERATOR` guard, forward declarations of the planned states (`_null`, `_true`, `_false`, `_string`, `_number`, `_blockscalar`, `_value`, `_sequence`, `_mapping`, `_document`, `_stream`) in `qor::protocols::generator::yaml`, each state added as it is implemented - mirroring the JSON `generator.h` shape.

## Implement the _null state

Create `generator/states/_null.h` and `_null.cpp`: a `qor::components::generator::GeneratorState` subclass exported with `qor_pp_module_interface(QOR_YAML)` that writes the four octets `null` into the generator `Context` (via `ASCIIChar` sub-states or direct `PutOctet`, matching whichever the JSON `_null` uses). Doc-link comment on the header per the conventions.

## Wire the library build

Edit `src/components/protocols/yaml/CMakeLists.txt`: add `generator/states/_null.cpp` to the `add_library` source list and append `qor_generator` to `target_link_libraries`. Gate: `qor_yaml` builds cleanly.

## Create the test exe target

Create `test/components/protocols/yaml/generator/CMakeLists.txt` (target `QORTestYAMLGenerator`, modelled on the JSON generator test CMakeLists but linking `qor_yaml` instead of `qor_jsondata`, plus `qor_generator`, `qor_generatorsource` and `qor_fileconnector` for the FileConnector) and `main.cpp` (FileSystem subsystem + Application shell, as the JSON generator main.cpp does).

## Register the test subdirectory

Add `add_subdirectory(components/protocols/yaml/generator)` to `test/CMakeLists.txt` (one line, beside the existing `components/protocols/yaml` entry).

## First test and gate run

Create `test/components/protocols/yaml/generator/test_yamlgenerator.cpp` with the first case: build a `Context` over a byte buffer, drive `_null`, assert the buffer holds `null` and the position is 4 (test-first: see it fail before the state exists if the order is reversed). Build `qor_yaml` and `QORTestYAMLGenerator`, run the exe from its build directory: `[OK](1/1)` + exit 0. This is the stage gate every later increment re-runs.
