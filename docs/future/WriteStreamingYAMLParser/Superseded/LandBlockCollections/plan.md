---
Type: Plan
Title: "Land block collections"
Parent: "../plan.md"
Level: 1
Items:
  - Title: Write parser/states/block.h
    Status: Atomic
    Content:
  - Title: Write block.cpp part 1 block_node and block_mapping
    Status: Atomic
    Content:
  - Title: Append block.cpp part 2 block_sequence
    Status: Atomic
    Content:
  - Title: Compile-check the block states
    Status: Atomic
    Content:
---

# Land block collections

Slug: `LandBlockCollections` - from "Land block collections" (PascalCased, 20 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandScalarLeaves`, `LandFlowCollections`, `SwapInRootState`, `SweepFixturesToForty`.

## Goal

Write `block_node`, `block_mapping`, `block_sequence` - the indentation-driven block states - compiling inert beside the HEAD scanner, with the write chunking that the file's size demands.

## Context

Inherited from `../plan.md` (Level 0): streaming state-per-state parser, `PASS: 40` + JSON green. Binding decisions: phase consume-or-pop (D3), slot stack (D4), never null child refs (D5), ported lenient semantics incl. sibling-`-`-closes-mapping and `inlineOnly` (D7), **chunked writes** (D10 - this exact file truncated twice at ~500 lines in the prior session). Prerequisites verified: env linked and inert; scalar leaves and flow states compile dead-linked.

Design settled in the prior session (the attempt's `block.h` may survive on disk; `block.cpp` never did):

- `block_node(header args: minIndent, inlineOnly)` with `bool m_pushed`: dispatch `Enter` = pick the child and `Workflow()->PushStep(m_child)` (raw pointer via `Ref<T>::operator T*`), set `m_pushed`; `Resume`/second entry = post-child attach then `PopStep()` itself. Dispatch order after starvation/EOS/column checks (column < minIndent or EOS -> attach `MakeNull`, pop): not-inlineOnly: `{`/`[` -> flow child; `AtDashSpace()==1` -> `block_sequence(col)`; `PeekKeyColon()==1` -> `block_mapping(col)`; then props (`&`/`!` resumable `ReadProperties`), `*` alias (`ReadAlias` + attach + pop); inlineOnly flow `{[` ; `|`/`>` -> `blockscalar(LineIndent())`; `"`/`'` -> quoted scalar; else plain scalar (record parent column). Post-child: plain -> `ResolveScalar`, quoted/block -> `MakeString`, collections no-op (already attached), then `PopStep()`.
- `block_mapping` phases `0 Entry, 1 AfterKey, 2 AfterColon, 3 NestedScan, 4 AfterValue` (+ `AddPairAndContinue`, `Finish`): `Entry` skips blank lines, ends the frame when the line column is below `m_col` (discard-line loop), `AtDashSpace()==1` ends it (sibling `-`), `?` explicit-key handling, then pushes a key `scalar` child (dq/sq/plain); `AfterKey` builds the `Pair` (`SetKey(m_scalarText)`, null value), commits `:`; `AfterColon` chooses nested-block value (eol/comment -> discard+skip blanks -> when a deeper line exists: **PushSlot(MapPair m_pair)** + `block_node(m_col+1,false)`, else attach `MakeNull`) or same-line value (**PushSlot(MapPair)** + `block_node(m_col,true)`); `AfterValue` = `PopSlot()` then `AddPairAndContinue` (push pair, `m_pair.Dispose()`, progress guard keyed on `ConsumedTotal()`, back to Entry); `Finish` = `AttachCompleted(Wrap(m_map))` + `PopStep` - never pops the slot the parent owns.
- `block_sequence` phases `0 Entry, 3 AfterDash, 2 NestedScan, 1 AfterItem` (+ `PushNullAndContinue`, `GuardContinue`): `Entry` = blank/marker/column checks (`AtDashSpace()==0` or shallower column ends the frame), commit the `-`, inline whitespace; `AfterDash` = eol/comment -> discard+skip -> `NestedScan` (deeper line -> **PushSlot(SeqItem m_seq)** + `block_node(m_col+1,false)`; else `PushNullAndContinue`) or same-line item (**PushSlot(SeqItem)** + `block_node(m_col+1,false)` equivalent); `AfterItem` = `PopSlot()` + guard + back to Entry; `Finish` = `Wrap(m_seq)` + `AttachCompleted` + `PopStep`. The SeqItem slot is pushed once and reused across items (D4 no-pop attach).
- Starvation anywhere -> `MORE_DATA`; every loop ends with the progress guard (force `Commit(1)` when an iteration consumed nothing and view remains).

## Decisions

Inherited (D1-D10), not restated. Plan-local locks: `block.cpp` is written as exactly two chunks - part 1 = `block_node` + `block_mapping`, part 2 = `block_sequence` appended with an Edit anchored on part 1's tail (the only write shape that survived the truncations); the attempt's `block.h` (with `int m_phase`, `bool m_pushed`, no `m_valuePending`) is copied from disk/git if present instead of rewritten.

## Write parser/states/block.h

Atomic: one file, `src/components/protocols/yaml/parser/states/block.h` (restore from the prior attempt if it survived; otherwise write per Context).

Units:
1. Check disk/git for the attempt's `block.h`; if present keep it; else declare `block_node` (`m_pushed`), `block_mapping` (phase enum ints), `block_sequence` (phase enum ints) with entry-lambda shape.

Stop condition: header declares the three classes with `m_phase`/`m_pushed`.

## Write block.cpp part 1 block_node and block_mapping

Atomic: one Write of the first chunk (~250 lines, inside the D10 budget).

Units:
1. File header + includes.
2. `block_node` full implementation (dispatch + post-child).
3. `block_mapping` full implementation (all phases, AddPairAndContinue, Finish).

Stop condition: file exists ending inside/after `block_mapping::Finish`, brace-balanced through part 1.

## Append block.cpp part 2 block_sequence

Atomic: one Edit anchored on part 1's last lines.

Units:
1. Append `block_sequence` full implementation (all phases, PushNullAndContinue, GuardContinue, Finish).
2. Verify all three class names appear exactly once in the file.

Stop condition: grep of `parser/states/block.cpp` lists `block_node`, `block_mapping`, `block_sequence` implementations.

## Compile-check the block states

Atomic: one edit plus one build plus one run.

Units:
1. `src/components/protocols/yaml/CMakeLists.txt`: add `parser/states/block.cpp`.
2. Build `--target QORTestYAML --config Debug`; grep `"\\): error|fatal error|Build FAILED"`.
3. `.\QORTestYAML.exe` - unreferenced, number must not move.

Stop condition: grep empty and `PASS: 40` unchanged.
