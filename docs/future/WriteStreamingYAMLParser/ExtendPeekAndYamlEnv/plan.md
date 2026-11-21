---
Type: Plan
Title: "Extend peek and YamlEnv"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Extend BufferContext with the peek trio
    Status: Refined
    Content: ./ExtendBufferContextWithP/plan.md
  - Title: Add the tag field to model::yaml::Value
    Status: Atomic
    Content:
  - Title: Repair and extend parser/env.h
    Status: Atomic
    Content:
  - Title: Repair and extend parser/env.cpp
    Status: Refined
    Content: ./RepairAndExtendParserEnvC/plan.md
  - Title: Link the env into the module and re-run the gates
    Status: Atomic
    Content:
---

# Extend peek and YamlEnv

Slug: `ExtendPeekAndYamlEnv` - from "Extend peek and YamlEnv" (PascalCased, 21 chars). Siblings: `RebuildComponentSkeleton`, `LandScalarLeaves`, `LandFlowCollections`, `LandBlockCollections`, `SwapInRootState`, `SweepFixturesToForty`.

## Goal

Land the multi-item peek extension (`BufferContext`/`Buffer`) and the complete shared `YamlEnv` - view, column tracking, probes, scalar resolution, wrap/attach helpers, slot stack, **anchor table and tag-handle storage** - plus the tag field added to `model::yaml::Value`, inert beside the HEAD scanner, gates unchanged.

## Context

Inherited from `../plan.md` (Level 0). Parent goal: strict full-grammar-conformant streaming parser, one class per structural production, 40 originals green plus growing grammar suite, JSON green. Parent decisions binding here: bounded peek with no backtracks (D2), slot-stack attachment (D4), anchor table + tag field on the model (D8), strict core-schema resolution for plain scalars (D7), gates green throughout (D9), chunked writes (D10). Prerequisite verified by the sibling `RebuildComponentSkeleton`: baseline gates green (`Covered: 40/40`, JSON exit 0). Sibling items after this: grammar foundation, flow grammar, block grammar, document layer, sweep.

Contracts this plan implements (the attempt's `parser/env.{h,cpp}` - 1006 lines - survives untracked on disk: **repair/diff against it, do not rewrite blind**, but these are the semantics):

- `BufferContext<uint32_t>`: `GetItems(pod_t*& data, size_t& count)` hands out the contiguous readable run (clamped by unread count **and** ring wrap), `UnreadCount()`, `ConsumeItems(size_t)`. Backed by `Buffer::GetItems` in `src/framework/data/pipeline/buffer.{h,cpp}`.
- `YamlEnv` (owned by the root state, passed to every child state by reference):
  - view: `bool Ensure(size_t n)` pulls unread context into an env-owned `std::deque<uint32_t>` until `ViewSize() >= n` (false = starved); `void Commit(size_t n)` pops the front, tracking `m_column`/`m_line` (newline bumps line, resets column); `uint32_t At(size_t k)`; `size_t ViewSize()`, `size_t ConsumedTotal()` (guard counter).
  - line probes, all returning `-1` starved / `0` no / `1` yes: `AtDashSpace()` (a `-` then space at current indent), `PeekKeyColon()`, `AtDocMarker()` (`---`/`...`); plus `Column()`, `LineIndent()`, `SkipBlankLines()`, `DiscardLine()`.
   - scalar plumbing: `ReadProperties()` (resumable `&anchor`/`!tag` capture into `m_anchor`/`m_tag`), `ReadAlias()`, `ResolveScalar(text)` - strict YAML 1.2 core-schema plain resolution (null/true/false/dec int/float per grammar; quoted scalars and tagged scalars bypass it) (D7).
   - properties storage (D8): anchor table `std::map<std::string, ref_of<model::yaml::Value>>` with `RegisterAnchor(name,v)` (at node finish, after attach) and `LookupAnchor(name)` for alias nodes (unknown name = error path); tag-handle table `std::map<std::string,std::string>` (handle -> prefix) filled by the directive productions, consulted by shorthand-tag resolution; resolved tag strings land on the node's `Value` (tag field added by the item below).
   - building: `Wrap(...)` for mapping/sequence, `MakeString`, `MakeNull` producing `ref_of<qor::protocols::model::yaml::Value>`; attach clears pending `m_tag`/`m_anchor` after applying them.
  - **slot stack**: `struct Pending` tagged for `RootDoc` / `MapPair(pair ref)` / `SeqItem(sequence ref)`; `PushSlot(Pending)` / `PopSlot()` over a `std::vector<Pending>`; `AttachCompleted(v)` writes `v` into `m_slots.back()` **without popping** (a `SeqItem` slot is reused across sibling items). The pusher pops the slot in its own AfterX resume; a state's `Finish()` attaches to the parent-pushed slot and never pops.

## Decisions

Inherited (D1-D16), not restated. Plan-local locks: the peek trio lives in `buffercontext.h`/`buffer.*`, not in a YAML-local ring buffer (the env just re-reads the same window); `Ensure` never reads past what the context already holds; the slot container is `std::vector<Pending>`, back = top; every probe distinguishes starved (`-1`) from absent (`0`) so callers return `MORE_DATA` instead of misparsing at EOF; the tag field on `model::yaml::Value` is a plain `std::string` with an accessor pair, defaulted empty - every existing consumer stays source-compatible. Refined 21 Nov 2026 under the Atomic audit: items 1 and 4 were multi-action sequences and got child plans (see root D16 tolerance); items 2, 3, 5 stay Atomic.

## Extend BufferContext with the peek trio

Refined: child plan `./ExtendBufferContextWithP/plan.md` - Buffer pair, then buffercontext trio, then build + JSON gate (framework buffer is shared with the JSON path).

## Add the tag field to model::yaml::Value

Atomic: one edit to `src/components/protocols/yaml/model/value.h` (+ its impl if the model uses out-of-line accessors).

Units:
1. Add `std::string m_tag` (resolved tag, empty = none) with `GetTag()`/`SetTag()` on `model::yaml::Value`.

Stop condition: header carries the field; build `QORTestYAML` clean (HEAD consumers untouched).

## Repair and extend parser/env.h

Atomic: one existing file, `src/components/protocols/yaml/parser/env.h` (140 lines, survives untracked from the prior attempt).

Units:
1. Diff against the contract above; declare what is missing (anchor table + `LookupAnchor`, tag-handle table, strict `ResolveScalar` surface, anything the old `std::deque` view lacks), keep what matches. Includes `<deque>` `<vector>` `<string>` `<map>` and the model/parser refs.

Stop condition: header carries the full contract; compiles via the next item's build.

## Repair and extend parser/env.cpp

Refined: child plan `./RepairAndExtendParserEnvC/plan.md` - five Atomic targeted-edit items over `env.cpp`, one contract cluster each (view/Commit/column; probes; strict `ResolveScalar` + properties/alias; anchor lookup + tag-handle storage; Wrap/makers/slot stack). Base is the surviving 866-line file: repair/diff in place, do not rewrite blind; compilation and gates land at the next item.

## Link the env into the module and re-run the gates

Atomic: one edit plus two gate runs.

Units:
1. `src/components/protocols/yaml/CMakeLists.txt`: add `parser/env.cpp` to `add_library` (everything else untouched).
2. Build `--target QORTestJSON QORTestYAML --config Debug`.
3. Run `.\QORTestYAML.exe` and `.\QORTestJSON.exe`.

Stop condition: grep empty, `Covered: 40/40` still printed, JSON exit 0 - the env is inert and the extension is proven safe.
