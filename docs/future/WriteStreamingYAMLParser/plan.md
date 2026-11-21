---
Type: Plan
Title: "Write a streaming YAML parser"
Parent: ""
Level: 0
Cursor: 7
Items:
  - Title: Rebuild the component skeleton
    Status: Refined
    Content: ./RebuildComponentSkeleton/plan.md
  - Title: Extend peek and YamlEnv
    Status: Refined
    Content: ./ExtendPeekAndYamlEnv/plan.md
  - Title: Land the grammar foundation
    Status: Refined
    Content: ./LandGrammarFoundation/plan.md
  - Title: Land the flow grammar states
    Status: Refined
    Content: ./LandFlowGrammar/plan.md
  - Title: Land the block grammar states
    Status: Refined
    Content: ./LandBlockGrammar/plan.md
  - Title: Land the document layer and root swap
    Status: Refined
    Content: ./LandDocumentLayer/plan.md
  - Title: Sweep conformance to green
    Status: Refined
    Content: ./SweepGrammarConformance/plan.md
---

# WriteStreamingYAMLParser

Slug: `WriteStreamingYAMLParser` - unchanged from the original chart. The tree was RE-CUT 21 Nov 2026 after user decisions locked strict full-grammar conformance and the one-class-per-structural-production design; the superseded collapsed-8-class children live in `./Superseded/` for reference, not as plan nodes.

## Goal

Build a streaming YAML 1.2.2 parser in `qor_yaml` that conforms to the full grammar in `test/data/yaml_grammar.md` - one State class per unique structural production (sections 6-9), character productions as named predicates - accepting every valid production and rejecting the invalid ones, keeping the 40-fixture suite at `Covered: 40/40`, a growing grammar-conformance fixture suite green, and QORTestJSON exit 0.

## Context

Charted 21 Nov 2026 (re-cut the same day). The grammar reference: `test/data/yaml_grammar.md`, 1574 lines, 211 productions (234 parameterized instances counted): **62 section-5 character productions, 52 section-6 structural instances (41 unique names), 73 section-7 (58 unique), 37 section-8 (30 unique), 10 section-9** - about **139 unique structural classes** total once parameter variants collapse to constructor args.

Measured harness facts (all re-verified 21 Nov 2026, they anchor every child):

- **Baseline is green today**: prebuilt `QORTestYAML.exe` from a tree matching HEAD prints **`Covered: 40/40`** - the buffered Scanner in `parser/states/_4/value.cpp` (~1400 lines) already passes all 40 fixtures including the "gap" ones; those comments are stale. QORTestJSON exit 0 (~105 s, mostly the 2 MB perf case).
- **Output format is exact**: QORTestYAML prints per-fixture `PASS`/`FAIL` lines then `Covered: <N>/<M>` - there is no `PASS: <N> of 40` string. Gate greps must use `Covered:`.
- Test app: `test/components/protocols/yaml/yamlreader.h` includes `src/components/protocols/yaml/parser/states/_4/value.h`, instantiates `ParserSink<qor::protocols::yaml::value>`, one reader instance per document (error latch never reset); final node must carry token `static_cast<uint64_t>(yamlToken::value)` and yield `AsRef<qor::protocols::yaml::ValueNode>()->GetObject()`. **The app's reader pipeline stays fixed; main.cpp's fixture table MAY now be extended** (new columns/rows) per the conformance decision D12.
- Fixtures: 40 files `test/data/yaml_*.yaml` (unchanged); grammar reference immutable. New conformance fixtures join the same folder (D12).
- **Engine contract** (verified `src/framework/app/workflow/fastflow.cpp:61-169`, `src/components/data/parser/parser.cpp:67-96`): `InnerParse` loops `while(!IsComplete() && HasData() && stack) CurrentStep()->Enter()`; `Drain` (EOS) loops `Enter` until the stack empties; `IsComplete()` (result SUCCESS) breaks both loops; `PushStep` takes a **raw** `Step*`; `PopStep` = `Leave(popped)`, pop, then synchronous `Resume(new top)` - and the loop re-enters top's `Enter` afterwards. Non-consuming non-popping states busy-spin; idempotent phase machines are mandatory (D3).
- **Prior-attempt files survive untracked on disk** (collapsed-8-class design): `parser/env.{h,cpp}` (1006 lines), `states/scalar.*` (484), `states/blockscalar.*` (274), `states/flow.*` (582), `states/block.h` (89, no block.cpp). They are NOT in the module CMake. Under the new design they are **semantic reference implementations** (folding, escapes, lenient edges to be made strict), not compiled code.
- HEAD's `_4/value.cpp` is the semantic reference for scalar folding/escape/number behavior only - never Read it whole (~20K tokens); grep targeted regions.

## Decisions

1. **One State class per unique structural production** (grammar sections 6-9, ~139 classes). Parameterized variants (`s-separate(n,BLOCK-OUT|BLOCK-IN|FLOW-OUT|FLOW-IN|BLOCK-KEY|FLOW-KEY)` etc.) collapse into ONE class with the parameters as constructor args/flags. Section-5 character productions become named predicates in a `charclass` layer (D10). Supersedes the earlier collapsed-8-class design (reference material in `./Superseded/`).
2. **Bounded multi-item peek**: extend `BufferContext` with `GetItems(pod_t*&, size_t&)` / `UnreadCount()` / `ConsumeItems(n)` (clamped by unread and ring-wrap) over `Buffer::GetItems`; `YamlEnv` keeps a contiguous `std::deque<uint32_t>` view with `Ensure(n)` / `Commit(n)` / `At(k)`. Lookahead is free - no save/restore backtracks anywhere.
3. **Every state handler is phase-based and idempotent.** `PopStep` calls `Resume(top)` and the engine loop later re-calls `Enter(top)`; starvation re-enters. Each class carries a phase int and every entry point dispatches on it; every handler consumes something or pops; a no-consumption loop iteration forces `Commit(1)` (progress guard keyed on `ConsumedTotal()`).
4. **Attachment is a slot stack on `YamlEnv`**: `PushSlot(Pending)` before pushing an attaching child; `AttachCompleted(v)` writes to `m_slots.back()` **without popping**; the pusher pops the slot in its own AfterX resume; a state's finish attaches its own wrap to the parent-pushed slot and never pops it.
5. **Never null a child ref after the child pops** (its frame may still be on the stack). Overwrite on next use; `Dispose()` only owned intermediates.
6. **Root keeps its name and path**: class `qor::protocols::yaml::value` in `parser/states/_4/value.h`, token `yamlToken::value`, final node `ValueNode`. The reader pipeline (`yamlreader.h`) stays fixed. The `value` root state drives the top-level `l-yaml-stream` production.
7. **Strict grammar conformance, not HEAD leniency**: valid inputs must parse per the productions; invalid ones (c-forbidden, tab used for indentation, malformed block header, unclosed flow at EOS) must latch the parser error. HEAD's lenient shortcuts (3-char doc markers only, EOS-lenient flow close, directive line-discard without validation) are REPLACED by grammar behavior; HEAD's scalar folding/escape/number semantics are still the porting reference.
8. **Model plumbing**: reuse `model::yaml::{Value,Mapping,Pair,Sequence,String,Number,...}` with ONE change - `model::yaml::Value` gains a tag string field (resolved tag stored, per user decision). Anchors: `YamlEnv` owns an anchor table `anchor name -> ref_of<Value>`; alias nodes resolve to the SAME model node object (spec aliasing).
9. **Gates**: `cmake --build cmakebuild --target QORTestJSON QORTestYAML --config Debug`; error grep `"\\): error|fatal error|Build FAILED"`. YAML runs from `cmakebuild\test\components\protocols\yaml\Debug\QORTestYAML.exe` (must run FROM that directory - fixture paths are relative). Gate before the document layer (items 1-5): all 40 original fixture rows stay green; grammar rows added by an item may show FAIL and are recorded as pending in that item's notes - dead-linked states cannot serve them yet. At and after the swap (item 6): the `Covered:` count over all rows is monotone up to full green. JSON exit 0 always, run from its Debug dir with a raised timeout.
10. **Character-predicate layer**: `parser/charclass.{h,cpp}` implements ALL 62 section-5 productions as named `static bool` predicates over `uint32_t` code points (table-driven ranges), named exactly after the productions (`c_printable`, `nb_json`, `ns_char`, ...). State classes call these - no inlined character tests.
11. **Context budget discipline (128K/session)**: each item runs in a fresh session reading only (a) this root plan, (b) its child plan, (c) the named source files. Grammar: never Read `yaml_grammar.md` whole (1574 lines ~30K tokens) - the owning child plan pins the section's line ranges (5: 26-392, 6: 393-684, 7: 685-1164, 8: 1165-1490, 9: 1491-1573), its exact production list, and inline-quotes the tricky RHS rules, so an executor Reads only its pinned range. Never Read HEAD `value.cpp` whole. Build output is grepped, never dumped. Per-item class writes are chunked (D14).
12. **Conformance fixtures**: each implementation item adds its own fixtures into `test/data/` (naming `yaml_g_<area>_<prod>.yaml`), one valid fixture per unique production (shared fixtures allowed for tightly-coupled chains) plus reject fixtures for the error cases, and extends `main.cpp`'s `fixtures[]` table with two new fields: expected status (`parse`/`error`) and expected root type (`null/true/false/number/string/sequence/mapping/-`). Existing 40 rows keep parse behavior. Assertions stop at status + root type.
13. **File grouping, not one file per class**: classes are grouped in coherent cluster files (e.g. `parser/states/foundational.{h,cpp}`, `directives.{h,cpp}`, `flow_quoted.{h,cpp}`, `flow_collections.{h,cpp}`, `block_scalars.{h,cpp}`, `block_collections.{h,cpp}`, `document.{h,cpp}`); every class still implements exactly one production.
14. **Write chunking**: a single Write over ~400-500 lines truncates ("JSON Parse error: Unterminated string"). Cluster files are written as Write part 1 + Edit-append anchored on the part-1 tail.
15. **Bottom-up order**: section 5 -> 6 -> 7 -> 8 -> 9. A production's classes are only compile-checked (dead-linked) until their children exist; full end-to-end gating starts at the document layer.
16. **Atomic tolerance (locked 21 Nov 2026 during Atomic audit)**: a `.h`/`.cpp` pair for one class counts as ONE named artifact; "build + run the gates" counts as ONE gate action. Sequences of differently-shaped operations across distinct artifacts still require refinement.
17. **Fixture-cluster tolerance (locked 21 Nov 2026)**: an implementation item's fixture set (its `yaml_g_*` files) written together with the matching `fixtures[]` rows in `main.cpp` counts as ONE fixture action. The files are data rows for one gate table, not independent artifacts.
18. **Bounded repair unit tolerance (locked 21 Nov 2026)**: a fix item whose edits are confined to a named file allow-list, scoped to a named fixture cluster (or re-claim list), and stopped by the monotone rerun gate counts as ONE Atomic repair action, however many fixtures it closes. Its decomposition happens at execution time against the recorded failure table, not at plan time.
19. **Execution cursor**: every plan.md in this tree carries `Cursor: <n>` in its front matter = count of this plan's items already executed green (protocol in `## Cursor protocol`). The cursor is the durable cross-session record of in-order progress; plan statuses (`Refined`/`Atomic`) stay planning state.

## Rebuild the component skeleton

Restore the buildable HEAD baseline (module tree + test app), re-prove `Covered: 40/40` and JSON exit 0 from a fresh build. Child plan: `./RebuildComponentSkeleton/plan.md`.

## Extend peek and YamlEnv

The `BufferContext`/`Buffer` peek trio plus the full shared `YamlEnv` (view/commit/column, probes, slot stack, **anchor table**, properties read/resolve), plus the tag field added to `model::yaml::Value` - inert beside the HEAD scanner, gates unchanged. Child plan: `./ExtendPeekAndYamlEnv/plan.md`.

## Land the grammar foundation

The charclass predicate layer (62 section-5 productions) and the section-6 structural classes: indent/line-prefix/empty/break/fold, separators/comments, directives, tag handles/prefixes, properties/anchors - dead-linked, compile-gated. Child plan: `./LandGrammarFoundation/plan.md`.

## Land the flow grammar states

Section 7 classes: double-quoted, single-quoted, and plain scalar chains, alias node, `in-flow`, flow sequence/mapping/pair entries and content/node dispatchers - dead-linked, compile-gated. Child plan: `./LandFlowGrammar/plan.md`.

## Land the block grammar states

Section 8 classes: block header/indentation/chomping chain, literal and folded content chains, block sequence/mapping entry productions and compact sequences/mappings - dead-linked, compile-gated. Child plan: `./LandBlockGrammar/plan.md`.

## Land the document layer and root swap

Section 9 classes (`l-yaml-stream` down to `c-forbidden`), then rewrite `parser/states/_4/value.{h,cpp}` from the buffered Scanner to the streaming root that pushes `l-yaml-stream` - the swap point where the new parser goes live and the grammar fixtures start running. Child plan: `./LandDocumentLayer/plan.md`.

## Sweep conformance to green

Record the fixture status table, fix the error/reject cluster and the folding/escape cluster, close strays, retire the legacy `_1/_2/_3` state sources, land the memory-bank records. Child plan: `./SweepGrammarConformance/plan.md`.

## Cursor protocol

Every plan.md in this tree carries `Cursor: <n>` in its front matter: the number of this plan's items already executed **green** (item completes only when its Stop condition holds). All plans start at `Cursor: 0`. Items are counted in front-matter order, 0-based indexing.

Execute/resume (pre-order):
1. Start at this root plan. In the current plan let `i = Cursor`.
2. If `i >=` item count, the plan is execution-complete. At the root the whole tree is done (handoff). Else return to the parent that descended here and advance the parent's `Cursor` by 1.
3. If item `i` has a non-empty `Content:` (child plan), descend into that child (this plan's cursor advances only after the child completes).
4. Otherwise item `i` is a leaf (`Atomic`, including D18-bounded repairs): run it to its Stop condition, then set this plan's `Cursor` to `i + 1`.
5. Persist every cursor bump immediately - it is the cross-session progress record.

A failed or partial item leaves the cursor where it is: next session re-runs it. Never skip ahead; never edit `Cursor` by hand except to bump it after a green Stop.

## Post-swap baseline

Captured 21 Nov 2026 by `LandDocumentLayer/RunAndRecordFirstFullCon` (fresh build, clean error grep).

- QORTestYAML: `Covered: 174/174` = 40/40 originals + 134/134 grammar (`yaml_g_*`) rows. Zero failing fixtures.
- QORTestJSON: exit 0 (from `cmakebuild\test\components\formats\json\Debug`; 2 MB perf case ~52.5 s warm).

The sweep sibling has no recorded failure clusters to start from: every fixture row in the table passes post-swap.
