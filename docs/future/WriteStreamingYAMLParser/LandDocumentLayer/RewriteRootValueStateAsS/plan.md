---
Type: Plan
Title: "Rewrite the root value state as the stream driver"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: Rewrite the value pair
    Status: Atomic
    Content:
  - Title: Run the swap gate pass
    Status: Atomic
    Content:
---

# Rewrite the root value state as the stream driver

Slug: `RewriteRootValueStateAsS` - from "Rewrite the root value state as the stream driver" (`the` dropped, PascalCased, 33 chars, capped at 24: tail `treamDriver` dropped). Siblings in `../plan.md`: document stream productions, first full conformance gate.

## Goal

Replace the buffered Scanner in `parser/states/_4/value.{h,cpp}` with the streaming root that drives `l-yaml-stream` - the swap point where the new parser goes live.

## Context

Inherited from `../plan.md` (Level 1): root keeps class `qor::protocols::yaml::value` at `parser/states/_4/value.h`, token `yamlToken::value`, final node `ValueNode` (D6); phase-idempotent states (D3); slot-stack attach (D4); completion by flag, never null child refs (D5). Root swap facts (adapted from the prior attempt): members `YamlEnv m_env` (built from `static_cast<pipeline::BufferContext<uint32_t>*>(GetParser()->GetContext())` on first run), `ref_of<ParserState>::type m_child`, first-run flag, `m_childPending` completion flag, progress guard on `ConsumedTotal()`, `m_lastDoc`. Finish: `PushNode(new_ref<ValueNode>(...))` wrapping the last document (env null for an empty stream), result SUCCESS, consumed length `m_env.ConsumedTotal()`, `PopStep`. `Fail` path keeps the error latch so reject fixtures report `error`, not crashes. The old buffered scanner body is deleted here; `git show HEAD:src/components/protocols/yaml/parser/states/_4/value.cpp` stays the grep-only semantic reference (D11). Tolerances: root D16 (pair = one artifact), D14 (two Writes).

## Rewrite the value pair

Atomic: one artifact pair `src/components/protocols/yaml/parser/states/_4/value.{h,cpp}` (header surface unchanged per D6; two Writes).

Body: env wiring on first run; child-completion resume (clear flag, `PopSlot()` if the root pushed the document slot, progress guard); `l_yaml_stream` loop - push `l_any_document` (raw `Step*` via `Ref<T>::operator T*`), set `m_childPending`, return; phase machine handles re-entry (D3); finish per Context; reject inputs latch error (D7) via the existing `Fail`/Serious path. Delete the buffered Scanner code.

Stop condition: pair rewritten; the old ring-buffer/scanner patterns are gone (grep the file); nothing else touched.

## Run the swap gate pass

Atomic: one gate action (root D16): build, run `.\QORTestYAML.exe` from `cmakebuild\test\components\protocols\yaml\Debug` and `.\QORTestJSON.exe` from its Debug dir (raised timeout).

Stop condition: build grep clean; QORTestYAML prints `Covered: N/M` with NO crash (any N) and exits; JSON exit 0 - the swap is live.
