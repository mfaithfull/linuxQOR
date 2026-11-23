---
Type: Plan
Title: "Split YAML parser states to one class per file"
Parent: ""
Level: 0
Cursor: 7
Items:
  - Title: Lift the shared state bases
    Status: Refined
    Content: ./LiftSharedStateBases/plan.md
  - Title: Split the structure states
    Status: Refined
    Content: ./SplitStructureStates/plan.md
  - Title: Split the directive and property states
    Status: Refined
    Content: ./SplitDirectivesAndProp/plan.md
  - Title: Split the flow scalar states
    Status: Refined
    Content: ./SplitFlowScalarStates/plan.md
  - Title: Split the flow collection states
    Status: Refined
    Content: ./SplitFlowCollections/plan.md
  - Title: Split the block scalar states
    Status: Refined
    Content: ./SplitBlockScalarStates/plan.md
  - Title: Split the block collection and document states
    Status: Refined
    Content: ./SplitBlockColAndDocStates/plan.md
---

# SplitStatesOneClassPer

Slug: `SplitStatesOneClassPer` - from "Split states one class per file" (22 chars). Follows the completed build tree `docs/future/WriteStreamingYAMLParser/` (202/202 green at the close); this tree is the refactor that its D13 ("file grouping, not one file per class") explicitly deferred.

## Goal

Land every one of the 140 `qor::protocols::yaml` state classes in `src/components/protocols/yaml/parser/states/` in its own `.h`/`.cpp` pair under grammar-group subfolders that each hold at most seven class pairs, with the per-TU anonymous-namespace probe machinery lifted into intermediate base classes, direct per-class includes at every call site, and `QORTestYAML` at `Covered: 202/202` after every folder.

## Context

Measured 22 Nov 2026, all re-verifiable from a clean build of `cmakebuild`:

- Baseline green: `cmake --build cmakebuild --target QORTestYAML --config Debug`, then run `cmakebuild/test/components/protocols/yaml/Debug/QORTestYAML.exe` **from that Debug directory** -> `Covered: 202/202`, exit 0. Fixture paths resolve relative to CWD; running from the repo root yields bogus results or a crash.
- Item 0 already landed (22 Nov 2026): `states/_4/value.{h,cpp}` -> `states/value.{h,cpp}`, guard `QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_VALUE`, `_4/` deleted, call sites (`parser/yamlparser.h`, `test/components/protocols/yaml/yamlreader.h`), `CMakeLists.txt` and the stale path comments in `parser/env.h` + `parser/nodes/document.h` updated; gate re-run green.
- Class census (140 total, `value` done):

| source header | classes | grammar |
|---|---|---|
| `states/foundational.h` | 19 + `EContext` | section 6 |
| `states/directives.h` | 14 | section 9 prefix |
| `states/tagprops.h` | 8 | section 6/9 properties |
| `states/flow_quoted.h` | 31 | section 7 scalars |
| `states/flow_collections.h` | 27 | section 7 collections |
| `states/block_scalars.h` | 19 + `EChomp` | section 8 scalars |
| `states/block_collections.h` | 11 | section 8 collections |
| `states/document.h` | 10 | section 9 |

- Include chain today (the only call-site edges that exist): `foundational.h` -> `parser/{tokens,env}.h`; `directives.h`/`tagprops.h`/`flow_quoted.h`/`block_scalars.h` -> `foundational.h`; `flow_collections.h` -> `flow_quoted.h` + `tagprops.h`; `block_collections.h` -> `block_scalars.h` + `flow_collections.h`; `document.h` -> `block_collections.h`; `value.h` -> `document.h`; consumers `parser/yamlparser.h` and `test/.../yamlreader.h` -> `value.h`. Each `.cpp` includes only its own header plus `parser/charclass.h` and two model headers where needed.
- Every `.cpp` carries a leading anonymous-namespace helper block shared by all classes in that TU: `block_collections.cpp` (26-457, `ESameKind`/`ENextKind`, `ScanIndent`, `DashShapeAt`, `MapEntryAt`, `PropsOnlyLineAhead`, `SameLineProbe`, next-line probes), `flow_collections.cpp` (bounded property-skipping key lookahead), `foundational.cpp` (`ConsumeWhiteRun`), `flow_quoted.cpp` (hex-escape decode), `directives.cpp`, `block_scalars.cpp`, `document.cpp` (peek/shape probes). These are the duplication the base-class decision removes.
- Grammar reference: `test/data/yaml_grammar.md`, line ranges 5: 26-392, 6: 393-684, 7: 685-1164, 8: 1165-1490, 9: 1491-1573. Never Read it whole; grep the pinned range for the class's production.
- Conventions that bind every new file (`memory-bank/codingConventions.md`): BSL license header first; guard = `QOR_PP_H_` + src-root-relative path upper-cased (e.g. `QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_INDENT_S_INDENT`) with `#endif//<guard>`; `.cpp` starts with `"src/configuration/configuration.h"`; a comment is at most two lines (the current headers carry long comment blocks - they move with their class but must be shortened to two lines, the grammar detail belongs in the plan/grammar file).
- Every new folder gets a `purpose.md` (`memory-bank/codingConventions.md`); stale `docs/wiki/` pages for `qor_yaml` re-queue through the post-commit hook (`tools/wiki-enqueue`), not by hand.

Inherited from `docs/future/WriteStreamingYAMLParser/plan.md` (still binding): D1 one class per unique structural production with parameter variants collapsed; D2 bounded lookahead only, no backtracking; D3 phase-based idempotent handlers; D4 slot-stack attach; D5 never null a popped child ref; D7 strict conformance; D8 pending-property/anchor application through `YamlEnv`; D11 context discipline; D15 bottom-up order. **Superseded here: D13 file grouping** - one class per file now wins.

## Decisions

1. **One class per `.h` and per `.cpp`** (user decision, 22 Nov 2026). 140 classes -> 140 pairs; `src/components/protocols/yaml/CMakeLists.txt` lists every `.cpp`.
2. **Shared probe machinery goes into intermediate base classes**, not helper headers: classes that share a probe, a lookahead, an accumulator or a slot-plumbing sequence derive from a common class that implements it (user decision, 22 Nov 2026). Bases live in the folder of the deepest group that needs them, or `parser/states/` when more than one group needs them; an anonymous-namespace block is deleted only after every class that used it derives from a base that provides it.
3. **Direct per-class includes** (user decision): no umbrella or index headers. A header includes the class headers whose types appear in its declarations; a `.cpp` additionally includes the headers of every class it constructs.
4. **Rule of seven per folder**: at most seven class pairs per folder; a folder that would exceed it splits along grammar lines, and the plan mirrors that split (at most seven items per `plan.md`).
5. **Verification granularity** (user decision): one `cmake --build cmakebuild --target QORTestYAML --config Debug` + run from the exe's own Debug dir after each subfolder completes; green = `Covered: 202/202` and exit 0, judged on stdout+stderr. `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug` regenerates after any `CMakeLists.txt` change (stale vcxproj -> `LNK2019`).
6. **Atomic tolerance**: one class move = its `.h`/`.cpp` pair + the include edges that point at it + its `CMakeLists.txt` line = ONE atomic action. One folder = one gate action. Deleting the vacated source header pair is one gate action per source header, taken only when its last class has moved.
7. **Folder naming mirrors the grammar**, not the old file names: `structure/` (section 6), `directives/`, `properties/`, `flow/{quoted,plain,...}/`, `blocks/{scalar,...}/`, `document/`, `value.{h,cpp}` at the `states/` root.
8. **Behaviour is frozen.** This tree moves code and lifts duplication into bases; it does not change any state's grammar decisions, phases, or attaches. Any behaviour change discovered while moving is recorded in the item's notes and fixed in a separate item, not silently.

## Lift the shared state bases

Refined: child plan `./LiftSharedStateBases/plan.md` - the base-class set that replaces the seven anonymous-namespace helper blocks and the duplicated absorbed machines, landed in place before the classes start moving so each move carries a class that already sits on its base.

## Split the structure states

Child plan `./SplitStructureStates/plan.md` - 19 section-6 classes + `EContext` out of `foundational.{h,cpp}` into `states/structure/{indent,linebreak,separator,comment}/`.

## Split the directive and property states

Child plan `./SplitDirectivesAndProp/plan.md` - 14 classes out of `directives.{h,cpp}` into `states/directives/{entry,yamlversion,tagdirective,tagprefix}/` and 8 out of `tagprops.{h,cpp}` into `states/properties/{anchor,tag}/`.

## Split the flow scalar states

Child plan `./SplitFlowScalarStates/plan.md` - 31 classes out of `flow_quoted.{h,cpp}` into `states/flow/quoted/{double,single,scalar,escape}/`, `states/flow/plain/{safe,line}/` and `states/flow/empty/`.

## Split the flow collection states

Child plan `./SplitFlowCollections/plan.md` - 27 classes out of `flow_collections.{h,cpp}` into `states/flow/{alias,sequence,node,pair,key}/` and `states/flow/mapping{,/entry}/`.

## Split the block scalar states

Child plan `./SplitBlockScalarStates/plan.md` - 19 classes + `EChomp` out of `block_scalars.{h,cpp}` into `states/blocks/scalar/{header,chomped,literal,folded,spaced,lines}/`.

## Split the block collection and document states

Child plan `./SplitBlockColAndDocStates/plan.md` - 11 classes out of `block_collections.{h,cpp}` into `states/blocks/{sequence,mapping/{frame,explicit,implicit}}/` and 10 out of `document.{h,cpp}` into `states/document/{affix,stream}/`.

## Handoff

All seven items are Refined; the tree is terminal. Land the work in item document order (bases first, then folders - the D15 bottom-up order keeps each move landing on classes and bases that already exist). For the item the user picks, the deepest complete plan is the entry point:

- `./LiftSharedStateBases/plan.md` (7 atomic base landings; start here)
- `./SplitStructureStates/plan.md` + `./SplitStructureStates/LandStructureHelperBases/plan.md`
- `./SplitDirectivesAndProp/plan.md` + `LandDirectiveHelperBases/`, `LandPropertyHelperBases/`
- `./SplitFlowScalarStates/plan.md` + `LandFlowHelperBases/`
- `./SplitFlowCollections/plan.md` + `LandFlowCollectionBases/`
- `./SplitBlockScalarStates/plan.md` + `LandBlockScalarBases/`
- `./SplitBlockColAndDocStates/plan.md` + `LandBlockColAndDocBases/`

Run each plan's atomic items with `/implement`, or break one out with `/to-tickets`. The root gate (`Covered: 202/202`, exit 0) closes every folder and every base landing.
