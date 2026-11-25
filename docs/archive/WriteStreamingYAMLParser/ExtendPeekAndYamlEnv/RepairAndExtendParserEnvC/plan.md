---
Type: Plan
Title: "Repair and extend parser/env.cpp"
Parent: "../plan.md"
Level: 2
Cursor: 5
Items:
  - Title: Audit the view Commit At and column tracking
    Status: Atomic
    Content:
  - Title: Audit the line probes with starved semantics
    Status: Atomic
    Content:
  - Title: Audit ReadProperties ReadAlias ResolveScalar
    Status: Atomic
    Content:
  - Title: Add anchor lookup and tag-handle storage
    Status: Atomic
    Content:
  - Title: Audit Wrap MakeString MakeNull slot stack
    Status: Atomic
    Content:
---

# Repair and extend parser/env.cpp

Slug: `RepairAndExtendParserEnvC` - from "Repair and extend parser/env.cpp" (PascalCased, `/` and `.` stripped, 27 chars, capped at 24: tail `pp` dropped). Siblings in `../plan.md`: `Extend BufferContext with the peek trio` (refined to `./ExtendBufferContextWithP/plan.md`), `Add the tag field to model::yaml::Value`, `Repair and extend parser/env.h`, `Link the env into the module and re-run the gates`.

## Goal

Repair and extend the surviving 866-line `src/components/protocols/yaml/parser/env.cpp` in place, one contract cluster per item, until the whole `YamlEnv` contract in the parent's `## Context` is present in the file.

## Context

Inherited from `../plan.md` (Level 1): the attempt's `parser/env.{h,cpp}` survives untracked - repair/diff against it, do not rewrite blind; targeted Edits only (a full chunked rewrite per D10/D14 only if the diff against the contract forces it - expected NOT to); probes distinguish starved (`-1`) from absent (`0`); strict core-schema `ResolveScalar` (parent D7 / root D7); slot stack: `AttachCompleted(v)` writes `m_slots.back()` WITHOUT popping, pusher pops in its own resume; anchor table `std::map<std::string, ref_of<model::yaml::Value>>`; tag-handle table `std::map<std::string,std::string>`; resolved tag strings land on the node's `Value` (tag field added by sibling item 2). Atomic tolerance (root D16). NOTE: `env.cpp` is NOT in the module CMake yet - compilation happens at parent item 5 (`Link...`); each item's stop condition is contract-presence in the file, not a build. Header work is sibling item 3, not this plan.

## Audit the view Commit At and column tracking

Atomic: targeted Edits on one artifact, `parser/env.cpp`.

Audit against contract: `bool Ensure(size_t n)` (pulls unread context into the env `std::deque<uint32_t>` until `ViewSize() >= n`; false = starved, never reads past what the context holds), `void Commit(size_t n)` (pops front, tracks `m_column`/`m_line`; newline bumps line, resets column), `uint32_t At(size_t k)`, `ViewSize()`, `ConsumedTotal()` guard counter. Fix drift.

Stop condition: cluster matches the contract verbatim in behavior; nothing else in the file touched.

## Audit the line probes with starved semantics

Atomic: targeted Edits on `parser/env.cpp`.

Audit `AtDashSpace()` (`-` then space at current indent), `PeekKeyColon()`, `AtDocMarker()` (`---`/`...`) - each returns `-1` starved / `0` no / `1` yes; plus `Column()`, `LineIndent()`, `SkipBlankLines()`, `DiscardLine()`.

Stop condition: every probe distinguishes starved from absent; callers-facing semantics per parent Context.

## Audit ReadProperties ReadAlias ResolveScalar

Atomic: targeted Edits on `parser/env.cpp`.

Audit resumable `ReadProperties()` (`&anchor`/`!tag` capture into `m_anchor`/`m_tag`), `ReadAlias()`, `ResolveScalar(text)` - REPLACE any lenient resolution with strict YAML 1.2 core-schema plain resolution (null/true/false/dec int/float per grammar; quoted and tagged scalars bypass it, root D7).

Stop condition: strictness implemented; surface matches the header (sibling item 3).

## Add anchor lookup and tag-handle storage

Atomic: targeted Edits on `parser/env.cpp` (additions, not repairs - the collapsed design lacked these).

Add `LookupAnchor(name)` (unknown name = error path), the tag-handle table accessors (handle -> prefix, filled by directive productions, consulted by shorthand-tag resolution), and tag-string application to finished `Value`s (attach clears pending `m_tag`/`m_anchor` after applying).

Stop condition: all three present; anchor table registration stays `RegisterAnchor` at node finish after attach.

## Audit Wrap MakeString MakeNull slot stack

Atomic: targeted Edits on `parser/env.cpp`.

Audit `Wrap(...)` (mapping/sequence), `MakeString`, `MakeNull` producing `ref_of<qor::protocols::model::yaml::Value>`; `RegisterAnchor`; `AttachCompleted` writes `m_slots.back()` WITHOUT popping (`SeqItem` slot reused across siblings); `PushSlot(Pending)`/`PopSlot()` over `std::vector<Pending>` tagged `RootDoc`/`MapPair`/`SeqItem`.

Stop condition: slot semantics exactly per parent Context; whole-file contract checklist (parent's `## Context` bullet list) all present - this closes the plan; compilation and gates land at parent item 5.
