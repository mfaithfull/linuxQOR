---
Type: Plan
Title: "Implement YAML review fixes"
Parent: ""
Level: 0
Cursor: 0
Items:
  - Title: Delete the dead state classes
    Status: Refined
    Content: ./DeleteDeadStateClasses/plan.md
  - Title: Delete dead predicates and aux code
    Status: Refined
    Content: ./DeleteDeadPredicatesAux/plan.md
  - Title: Fix the three conformance bugs
    Status: Refined
    Content: ./FixThreeConformanceBugs/plan.md
  - Title: Fix directive and URI validation
    Status: Refined
    Content: ./FixDirectiveUriValidation/plan.md
  - Title: Factor the live duplicates
    Status: Refined
    Content: ./FactorLiveDuplicates/plan.md
  - Title: Collapse the ctor boilerplate
    Status: Refined
    Content: ./CollapseCtorBoilerplate/plan.md
  - Title: Grammar doc and close-out
    Status: Refined
    Content: ./GrammarDocAndCloseOut/plan.md
---

# ImplementYamlReviewFixes

Slug: `ImplementYamlReviewFixes` - from "Implement YAML review fixes" (23 chars, inside the 24 cap; no collision with `SplitStatesOneClassPer`, `WriteStreamingYAMLParser`, `SourceCommentShadowTree`). Uniqueness is stored here, not recomputed.

## Goal

Land every recommendation of `docs/yamlreview.md` on the QOR YAML parser: delete the 41 dead state classes, 31 dead `charclass` predicates and dead auxiliary code; fix the three probe-confirmed grammar non-conformances and the four directive/URI validation gaps; factor the live duplicates and the ctor boilerplate onto the existing base-class pattern; correct the grammar document - with a `// doc:` link and a contract doc for every edited source file, and `QORTestYAML` green after every step.

## Context

- Review: `docs/yamlreview.md` - axes unused code, duplicate code, grammar conformance against the reference grammar `test/data/yaml_grammar.md`. Baseline at review time: 202 grammar fixtures pass; all 41 dead classes are compiled (CMakeLists lists every file on disk), so "unused" means compiled-but-unreachable.
- Parser: `src/components/protocols/yaml/` - `model/`, `parser/` (`charclass.{h,cpp}`, `env.{h,cpp}`, `tokens.h`, `yamlparser.h`, `nodes/`, `states/`), `qor_yaml.cpp`, `yaml.cpp`. `parser/states/` is one class per `.h`/`.cpp` pair under grammar-group folders (`structure/`, `directives/`, `properties/`, `flow/{quoted,plain,...}/`, `blocks/{scalar,...}/`, `document/`, `base/`), each folder holding a `purpose.md` - the landed result of the terminal tree `docs/future/SplitStatesOneClassPer/`. `src/components/protocols/yaml/CMakeLists.txt` lists 178 `.cpp`.
- Tests: `test/components/protocols/yaml/` - `QORTestYAML` (`main.cpp` holds the fixture rows, `yamlreader.h` holds `ParserSink<value>`, which is the only live caller of `states/value.cpp`). Gate: `cmake --build cmakebuild --target QORTestYAML --config Debug`, then run `cmakebuild/test/components/protocols/yaml/Debug/QORTestYAML.exe` **from its own Debug directory** - test exes resolve `test/data` relative to CWD; running from the repo root yields bogus results or a crash. Regenerate with `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug` after any `CMakeLists.txt` change (stale vcxproj -> `LNK2019`).
- Grammar reference: `test/data/yaml_grammar.md` - never Read whole; grep the pinned ranges (section 5: 26-392, 6: 393-684, 7: 685-1164, 8: 1165-1490, 9: 1491-1573).
- Docs convention: `docs/src/README.md` + `AGENTS.md` - the source points at its doc: a `// doc: docs/src/<path>/<name>.md` line sits after the license header; contract docs live under `docs/src/components/protocols/yaml/` mirroring the source path; docs record contracts (invariants, guarantees, assumptions, decisions) and must contain no code metrics.
- Inherited from `docs/future/SplitStatesOneClassPer/plan.md` (still binding): D1 one class per unique structural production; D2 bounded lookahead only, no backtracking; D3 phase-based idempotent handlers; D7 strict conformance; D11 context discipline. Comment cap: at most two lines per comment (`memory-bank/codingConventions.md`).
- Review staleness (verified 24 Nov 2026): the review's symbol names are authoritative, its paths/line numbers and several helper names have drifted. Confirmed absent from the tree: `states/base/frame_helpers.h` and its `IndentAt`/`EmptyAt`/`BreakTrimLenAt`; `BlockHeaderLenAt`; `YamlEnv::PeekTagHandleAt` (actual: `TagHandleProbeBase::TagHandleAt`, `states/base/tag_handle_probe_base`); `states/base/flow_entry_frame_base.cpp` (actual: `flow_entry_chain_base.cpp`); `states/blocks/scalar/block_scalar_probe_base.cpp` (actual: `block_shape_probe_base`/`block_scalar_content_frame_base`/`block_scalar_line_shape_base` in `states/base/`); `plain_probe_base.cpp` (actual: `states/base/plain_safe_probe_base.cpp`). Confirmed wrong paths: `l_directive_document.cpp` lives in `states/document/stream/`; `anchor_property_probe_base.{h,cpp}` in `states/properties/` (not `anchor/`); `flow_value_chain_base.cpp` in `states/flow/mapping/entry/`; `l_block_map_explicit_value.cpp` in `states/blocks/mapping/explicit/`; `c_quoted_quote`/`ns_single_char`/`nb_single_char`/`ns_double_char`/`nb_double_char` in `states/flow/quoted/escape/`; `nb_single_text`/`nb_double_text` in `states/flow/quoted/scalar/`; `c_document_end`/`c_forbidden` in `states/document/affix/`. Re-locate every cited site by symbol grep before editing.

## Decisions

1. **Full scope, review §4 order** (user, 24 Nov 2026): all five stages - deletions first (fixture run must stay green), then the three probe-confirmed conformance fixes, then the directive/URI validation fixes, then the live-duplicate factoring and ctor boilerplate, then the grammar-document edits. Behaviour is frozen in the deletion and factor items; behaviour changes only in the two conformance items.
2. **Delete the 31 dead `charclass` predicates** (user, 24 Nov 2026): the production-to-predicate mapping is no longer the project's organizing convention; `charclass` keeps only predicates with live callers; `YamlEnv::IsSpace/IsEol/IsHexDigit` delegate to `charclass` (review §2.6 single source of truth).
3. **`// doc:` linking** (user, 24 Nov 2026): every source file *edited* by this effort gets a `// doc: docs/src/<path>/<name>.md` line after its license header **and** a contract doc under `docs/src/components/protocols/yaml/` in the same change. Deleted files need neither. Docs follow `docs/src/README.md` (contracts, no metrics).
4. **Fixtures are the regression record**: the review's probe fixtures become permanent rows (`yaml_g_*` names, expected `parse`) kept with their fixes, and each conformance fix adds its reject-side/accept-side fixtures. The fixture count grows past 202; the new count is the green bar for every later item.
5. **Gate after every atomic group**: build `QORTestYAML` + run from the exe's own Debug directory; green = every fixture covered, exit 0, judged on stdout+stderr.
6. **`purpose.md` upkeep** (review §1.3): per-directory `purpose.md` rows and stale "Not implemented:" notes are updated in the same change as the deletions they describe.
7. **Wire helper is a yaml-local free function** (user, 24 Nov 2026): no yaml-local `State` base exists - `Enter`/`Resume` are `std::function` members of the framework `qor::ParserState` (`src/components/data/parser/state.h`, base `fastflow::Step`), shared with io/http parsers. The helper is a free function template (e.g. `WireRun(state, &X::Run)` / `WireRun(state, &X::EnterFn, &X::ResumeFn)`) in a small header under `parser/states/`; no framework edit, no re-parenting of the ~140 states.
8. **§2.2 already landed** (user, 24 Nov 2026): `states/base/flow_key_entry_frame_base.{h,cpp}` exists and all five key-entry states already inherit it - the review is stale. The FactorLiveDuplicates item is dropped; the factor stage has four targets.

## Delete the dead state classes

Refined - see `./DeleteDeadStateClasses/plan.md`. The 41 compiled-but-unreachable state classes of review §1.1 (directives 13, properties 7, structure 8, flow/quoted/plain 13), deleted cluster by cluster with a gate run per cluster; deletion is the dedup (their logic already lives in the live inliners/probe bases), so no factoring.

## Delete dead predicates and aux code

Refined - see `./DeleteDeadPredicatesAux/plan.md`. The 31 dead `charclass` predicates (§1.2, decision 2 - the review's shorthand names do not exist in the code; the child plan lists the 31 actual identifiers, verified by zero-caller grep over all 62 declarations), the never-called `YamlEnv` methods and `m_line` (§1.3), `model/character.h`, the `parser/yamlparser.h` umbrella, `yamlTokenNames`, and the `init_yaml` placeholder - plus the §2.6 delegation of `IsSpace/IsEol/IsHexDigit` to `charclass`.

## Fix the three conformance bugs

Refined - see `./FixThreeConformanceBugs/plan.md`. The three probe-confirmed non-conformances: `s-l-comments` after a directive must be `l-comment*` (§3.1 HIGH), cross-line `s-separate(n,c)` inside `c-ns-properties(n,c)` (§3.2 MEDIUM), and the alias-name predicate that contradicts `ns-anchor-name` registration (§3.3 MEDIUM). Each fix lands with its probe fixture promoted to a permanent regression row.

## Fix directive and URI validation

Refined - see `./FixDirectiveUriValidation/plan.md`. The four directive-classification gaps (§3.4-3.7): reserved-directive fallback instead of hard error, `%XX` URI-escape validation at the three call sites, the `ns-global-tag-prefix` first-character rule, and the reserved-directive line-end tolerance.

## Factor the live duplicates

Refined - see `./FactorLiveDuplicates/plan.md`. Four live factor targets of §2.1-2.5: the 4x block node-dispatch chain onto a `BlockNodeChainBase`, the quoted-scalar wrappers, the block-scalar header scan onto the existing header machinery, and the triple marker-probe in `env.cpp`/`l_yaml_stream.cpp`. §2.2 (flow key-entry clones) already landed with the SplitStates tree (decision 8). Only after the tree is lean (review §4 stage 4).

## Collapse the ctor boilerplate

Refined - see `./CollapseCtorBoilerplate/plan.md`. The `Enter = [this]{...}; Resume = [this]{...};` repetition at ~140 state ctors (§2.7): one yaml-local free-function helper (decision 7), then the call-site rewrite in folder-group batches with a gate per batch.

## Grammar doc and close-out

Refined - see `./GrammarDocAndCloseOut/plan.md`. The three grammar-document corrections (§3.8 + conformance notes: C1 controls in `nb-json`, the mid-stream BOM alternative, `,` in `c_flow_indicator`), the `// doc:` + contract-doc coverage audit over every edited file, and the memory-bank/records update.

## Handoff

All seven items are Refined; the tree is terminal. Execute in item document order (the review §4 order is load-bearing: deletions keep the fixture bar green, conformance fixes set the new fixture bar, factoring lands on the lean tree, boilerplate lands last). For the item the user picks, the deepest complete plan is the entry point:

- `./DeleteDeadStateClasses/plan.md` (4 atomic cluster deletions; start here)
- `./DeleteDeadPredicatesAux/plan.md` (4 atomic deletions/delegations)
- `./FixThreeConformanceBugs/plan.md` (3 atomic fixes + regression fixtures)
- `./FixDirectiveUriValidation/plan.md` (3 atomic fixes + fixtures)
- `./FactorLiveDuplicates/plan.md` (4 atomic base landings/rebases; §2.2 already landed)
- `./CollapseCtorBoilerplate/plan.md` + `./CollapseCtorBoilerplate/RewriteCtorBatches/plan.md` (helper + 6 atomic batches)
- `./GrammarDocAndCloseOut/plan.md` (3 atomic close-out actions)

Run each plan's atomic items with `/implement`, or break one out with `/to-tickets`. The gate (`QORTestYAML` green, run from its own Debug directory) closes every item.

