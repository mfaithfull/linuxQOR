---
Type: Plan
Title: "Swap in the root state"
Parent: "../plan.md"
Level: 1
Items:
  - Title: Rewrite parser/states/_4/value.h as the streaming root
    Status: Atomic
    Content:
  - Title: Rewrite parser/states/_4/value.cpp as the streaming root
    Status: Atomic
    Content:
  - Title: Build and record the first real PASS count
    Status: Atomic
    Content:
---

# Swap in the root state

Slug: `SwapInRootState` - from "Swap in the root state" (`the` dropped, PascalCased, 15 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandScalarLeaves`, `LandFlowCollections`, `LandBlockCollections`, `SweepFixturesToForty`.

## Goal

Replace the buffered Scanner in `parser/states/_4/value.{h,cpp}` with the streaming root state that owns the `YamlEnv` and pushes `block_node` per document - the swap that starts producing real fixture results.

## Context

Inherited from `../plan.md` (Level 0): streaming state-per-state parser, final target `PASS: 40`. Binding decisions: **class stays `qor::protocols::yaml::value` at `parser/states/_4/value.h`** - the test app include, `ParserSink<value>` instantiation, `yamlToken::value` token and `ValueNode::GetObject()` contract are fixed (D6); slot-stack root rule (`PushSlot(RootDoc)` before pushing the document's node, pop after it completes) (D4); phase-consume-or-pop (D3); ported semantics - `%` directives discarded, `---`/`...` consume exactly 3 (D7); gates: after this item the YAML count may change but the parser must not crash (statuses are data); JSON stays exit 0 (D9). Prerequisites verified by siblings: env + scalar leaves + flow + block all compile dead-linked, gates green.

Root design settled in the prior session:

- Members: `YamlEnv m_env` (built from `static_cast<pipeline::BufferContext<uint32_t>*>(GetParser()->GetContext())` on first run), `ref_of<ParserState>::type m_child`, `bool m_init`, `bool m_childPending` (child-completion detector - the flag, **not** nulling the child ref, D5), `size_t m_guard`, `ref_of<model::yaml::Value> m_lastDoc`.
- `Run()`/`Prepare` loop: first-run env init; if `m_childPending` -> clear flag, `PopSlot()` (the RootDoc slot the root pushed), progress guard; loop: `SkipBlankLines`; starved -> `MORE_DATA`; `%` -> `DiscardLine` and continue; `AtDocMarker()` (-1 -> `MORE_DATA`, 1 -> `Commit(3)`, continue); guard snapshot `ConsumedTotal()`; **`PushSlot(RootDoc)`**; push `block_node(m_env.Column(), false)`; `m_childPending = true`; return.
- `Emit`/finish at stack drain / EOS: push exactly one final node - `GetParser()->PushNode(new_ref<ValueNode>(...))` wrapping `m_lastDoc` (or `MakeNull` when no document parsed), `m_result.code = SUCCESS`, consumed length = `m_env.ConsumedTotal()`, `PopStep()`. The `Fail` path keeps the old state's error-latch behavior so `yamlreader.h` still reports `error` status where the grammar demands it.
- One document per reader run in practice (reader uses one instance per doc); multi-doc files end with the last document as the produced node - same as the HEAD Scanner's observable behavior.

## Decisions

Inherited (D1-D10), not restated. Plan-local locks: this item is the swap point - after it the HEAD scanner is gone (its semantics already ported per D7, `git show HEAD:...` still the reference); completion detection is the boolean flag (D5); the root pushes/pops exactly one slot per document and never lets a document's `block_node` pop it.

## Rewrite parser/states/_4/value.h as the streaming root

Atomic: one file rewrite, `src/components/protocols/yaml/parser/states/_4/value.h`.

Units:
1. Keep the include-guard, module macro surface, token (`yamlToken::value`) and class name `value`; replace the buffered Scanner members with the Context's root design (env, child ref, flags, guard, last-doc ref); keep `Prepare/Emit/Fail` overrides.

Stop condition: file declares `value` with `m_env`, `m_child`, `m_childPending`, `m_lastDoc`.

## Rewrite parser/states/_4/value.cpp as the streaming root

Atomic: one file rewrite, `src/components/protocols/yaml/parser/states/_4/value.cpp` (one Write within budget).

Units:
1. First-run env wiring from the parser context.
2. `m_childPending` resume: clear flag, `PopSlot()`, progress guard.
3. Top-level loop: blanks / `%` directive / doc marker / starvation, `PushSlot(RootDoc)`, push `block_node(Column(), false)`.
4. Finish: `ValueNode` wrap of `m_lastDoc` (null fallback), `PushNode`, `SUCCESS`, `ConsumedTotal()` length, `PopStep`.

Stop condition: file has no reference to the old buffered scanner helpers (grep the file for the old ring/`p = save` patterns - none).

## Build and record the first real PASS count

Atomic: one build, one run, one recorded line.

Units:
1. `cmake --build cmakebuild --target QORTestYAML --config Debug`; grep `"\\): error|fatal error|Build FAILED"`.
2. `.\QORTestYAML.exe` - record `PASS: <N>` and the failing fixture names.
3. `.\QORTestJSON.exe` - exit 0.

Stop condition: the run prints a `PASS: <N>` line with **no crash** (any N, failures expected and fed to `SweepFixturesToForty`), grep empty, JSON exit 0.
