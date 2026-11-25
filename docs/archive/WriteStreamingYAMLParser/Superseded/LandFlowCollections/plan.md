---
Type: Plan
Title: "Land flow collections"
Parent: "../plan.md"
Level: 1
Items:
  - Title: Write parser/states/flow.h
    Status: Atomic
    Content:
  - Title: Write parser/states/flow.cpp in chunks
    Status: Atomic
    Content:
  - Title: Guard Finish against a null container
    Status: Atomic
    Content:
  - Title: Compile-check the flow states
    Status: Atomic
    Content:
---

# Land flow collections

Slug: `LandFlowCollections` - from "Land flow collections" (PascalCased, 20 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandScalarLeaves`, `LandBlockCollections`, `SwapInRootState`, `SweepFixturesToForty`.

## Goal

Write `flow_mapping` and `flow_sequence` - the `{ a: b }` / `[ x, y ]` states with phase machines and slot pushes - compiling inert beside the HEAD scanner.

## Context

Inherited from `../plan.md` (Level 0): streaming state-per-state parser, `PASS: 40` + JSON green. Binding decisions: phase-based consume-or-pop (D3), slot-stack attachment (D4), free peek via env (D2), lenient flow close at EOS and raw flow keys (D7), chunked writes (D10). Prerequisites verified by siblings: `YamlEnv` linked and inert; `scalar`/`blockscalar` leaves compile and attach-through-slot-then-PopStep.

Design settled in the prior session (the attempt's `flow.{h,cpp}` may survive on disk - diff against it, these are the semantics):

- `flow_mapping` phases: `0 Entry` (after `{`, skip blanks/newlines, `}`/EOS check), `1 AfterKey`, `2 ColonCheck` (commit `:` else value-less key), `3 ValueStart` (dispatch the value), `4 AfterValue` (`,` continue / `}` Finish). Value-kind enum `VNone/VScalar/VQuoted/VBlock/VAlias/VAttached`: nested `{`/`[` children **PushSlot(MapPair m_pair)** first and push the child, resume in `4` by popping the slot and continuing; scalar/quoted/block/alias values set `m_pair` directly, call `e.RegisterAnchor`, clear `m_tag`/`m_anchor`; `AddPairAndContinue` pushes the pair, `m_pair.Dispose()` (never `= nullptr`), progress guard, re-Entry. Keys are raw text read by the env (no props on keys).
- `flow_sequence` phases: `0 Entry`, `3 ValueStart`, `1 AfterValue` (+ `PushAndContinue` for direct scalars/aliases/nuls, nested children via **PushSlot(SeqItem m_seq)**, pop in AfterValue; `}`/`]`/EOS -> Finish).
- Both: `Finish()` = `e.AttachCompleted(e.Wrap(container)); PopStep();` and set complete - attaches to the slot the *parent* pushed, never pops a slot itself.
- Known gap found in the attempt: if `Finish` runs before the container was ever created (`AtEnd` immediately at dispatch), `Wrap(m_map)`/`Wrap(m_seq)` deref a null ref - the next item patches it.

## Decisions

Inherited (D1-D10), not restated. Plan-local locks: value-kind tagging drives the AfterValue resume so each entry point is idempotent (D3); the SeqItem slot is pushed **once** per sequence and reused across sibling items (D4's no-pop attach); flow members never null child refs (D5).

## Write parser/states/flow.h

Atomic: one new file, `src/components/protocols/yaml/parser/states/flow.h`.

Units:
1. Declare `flow_mapping` (phases, `EValueKind`, members `m_opened/m_phase/m_valueKind/m_map/m_pair/m_child/m_guard`) and `flow_sequence` (phases, `m_seq/m_child/m_guard`), entry-lambda shape like HEAD states.

Stop condition: file exists; compiles via the fourth item.

## Write parser/states/flow.cpp in chunks

Atomic: one new file written in two chunks (D10 - a single Write of this size truncated in the prior session).

Units:
1. Write part 1: `flow_mapping` full implementation.
2. Edit-append part 2 using part 1's tail as the anchor: `flow_sequence` full implementation.
3. Confirm both classes present and brace-balanced (grep the file for both class names, one `Finish` each).

Stop condition: the two class names and two `Finish` bodies exist in one file.

## Guard Finish against a null container

Atomic: two tiny edits in `parser/states/flow.cpp`.

Units:
1. `flow_mapping::Finish`: `if(m_map.IsNull()) m_map = new_ref<model::yaml::Mapping>();` before `Wrap`.
2. `flow_sequence::Finish`: same guard with `model::yaml::Sequence`.

Stop condition: re-read shows both guards immediately before each `Wrap` call.

## Compile-check the flow states

Atomic: one edit plus one build plus one run.

Units:
1. `src/components/protocols/yaml/CMakeLists.txt`: add `parser/states/flow.cpp`.
2. Build `--target QORTestYAML --config Debug`; grep `"\\): error|fatal error|Build FAILED"`.
3. `.\QORTestYAML.exe` - unreferenced, number must not move.

Stop condition: grep empty and `PASS: 40` unchanged.
