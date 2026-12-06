---
Type: Plan
Title: "Error recovery fidelity"
Parent: "../plan.md"
Level: 1
Cursor: 2
Items:
  - Title: Spec consume-a-rule recovery
    Status: Atomic
    Content:
  - Title: Recovery fixtures gate
    Status: Atomic
    Content:
---

## Goal

Bound the deferred "full spec error-recovery fidelity" item (D146 refines D125): the drop-rule recovery becomes the CSS Syntax §5.4.4 consume-a-rule - a malformed rule discards exactly its own prelude + balanced block (or prelude + `;`) and parsing continues with the next rule, at top level and inside blocks.

## Context

Inherited from the parent plan (5 Dec 2026):

- Parent goal: complete the BuildQorCssLibrary deferred categories on the finished, green `qor_css`; this last item tightens recovery fidelity after the grammar changes from nesting, comments, and at-rule specialization landed.
- Locked decisions: D139 (scope), D146 (bounded consume-a-rule - this plan), D140-D145 (siblings, all Refined when this runs). Inherited from qor_css: D125 (drop-rule base - refined, not replaced: malformed input still yields a model without the rule, never a fatal failure), D122-D124 (grammar/tokenizer shape), D133 (amended by D142 - nested rules parse in qualified blocks, so nested recovery now has real block content to recover inside), D128/D119 (test chain + gate). Inherited: D69, D78, D84, D86.
- Sibling root items: none after this - this is the last item of the root plan.

Evidence of the recovery state (read 5 Dec 2026):

- `parser/states/recovery.h` `recovery` (header-only state, D125): one nesting counter over `[-{`/`]-}`/`()`, consumes to a nesting-0 `;` (consumed) or nesting-0 `}` (rejected, ended) or EOF; the `consumed == 0` + `}` case rejects and FAILURES so the enclosing list stops instead of looping.
- The gap vs §5.4.4: consume-a-rule stops at the end of the *malformed rule's own* balanced block (or at a nesting-0 `;`), so the rules after it in the same block/stylesheet still parse; today a malformed nested rule swallows the rest of its enclosing block (recovery runs to the enclosing `}`), and a malformed block-less rule at top level runs to the next `;`/`}`/EOF.
- `_1/stylesheet` top-level loop and `_2/{atrule,qualifiedrule,declarationlist}` blocks all route parse failures into `recovery`; existing drop-rule fixtures in `test/components/formats/css/parse_tests.cpp` pin today's behavior (the D133 one already flipped in the CssNesting item).

## Decisions

Choices this plan locks:

- **Rework `recovery` to §5.4.4 consume-a-rule**: consume the malformed rule's prelude as component values at nesting 0 (`[-(` tracked and closed); terminators - a nesting-0 `;` is consumed and the rule ends; a nesting-0 `{` switches to consuming one balanced block (all nesting inside it consumed, its matching `}` included) and the rule ends there; EOF ends it; inside a block, a prelude that hits the enclosing block's `}` having consumed nothing keeps today's reject-and-FAILURE path (the enclosing list must stop, not loop).
- **Top-level stray `}`**: `_1/stylesheet` consumes a stray nesting-0 `}` and continues (spec parse error, skip token) instead of failing the stylesheet - verify current behavior first; change only if it does not already skip.
- **Declaration-level recovery unchanged**: a malformed declaration inside a block still drops via the `_3/declaration`/`_2/declarationlist` fall-through to a `;` or the block `}` (D131 machinery) - this plan pins it with fixtures, it does not rework it.
- **Bounded**: no bad-token reconstruction, no `@charset`/BOM edge handling, no error-event reporting - the model-without-the-rule contract (D125) and the §9 round-trip gate stay the only observables.

## Spec consume-a-rule recovery

Rework `parser/states/recovery.h` per Decisions (prelude-then-balanced-block stop rule, `consumed == 0` guard kept); check `_1/stylesheet`'s stray-`}` handling and fix only if needed. Update in this item any existing drop-rule fixtures in `test/components/formats/css/parse_tests.cpp` that pinned the swallow-the-rest-of-the-block behavior to the new consume-a-rule shape - the gate stays green. Stop condition: `qor_css` builds and `QORTestCSS.exe` exits 0.

## Recovery fixtures gate

Add `test/components/formats/css/parse_tests.cpp` fixtures pinning the bounded behavior: malformed at-rule with a block at top level (following rules parse), malformed qualified rule with a block, malformed nested rule inside an `@media` block (the rest of the block parses), malformed block-less rule terminated by `;`, stray top-level `}`, unterminated block at EOF (rule dropped, model otherwise intact), malformed declaration (declaration dropped, rule kept). Gate run (D78): build `qor_css QORTestCSS`, run `QORTestCSS.exe`. Stop condition: exit 0 with the recovery fixtures included.

Landed (5 Dec 2026): `QORTestCSS.exe` 94/94 exit 0, `QORTestHTML.exe` 79/79 exit 0. Recovery fixtures: `cssRecoveryMalformedNestedRuleKeepsRestOfBlock` (`@ ;` in `@media`), `cssRecoveryMalformedRuleSemicolonTerminated` (`p; q{...}`), `cssRecoveryMalformedAtRuleInBlockKeepsRest` (`p { color: red; @bad } q{...}` - malformed at-rule consumed to the enclosing `}`, rule kept), `cssRecoveryStrayTopLevelBraceClose`, `cssRecoveryUnterminatedBlockAtEof`, `cssRecoveryMalformedDeclarationKeepsRule`.

Finding: the §5.4.4 *block-mode* branch of `recovery` (prelude reaching a nesting-0 `{`) is unreachable under the current grammar, because `deferred<qualifiedrule>`'s `preludeRun` claims any prelude that reaches a nesting-0 `{` (it stops there and succeeds), and `preludeRun`/`recovery` share the same nesting-0 `;`/`}` stop tokens - so a malformed rule can never pass a `;`/`}` to reach a later `{`. Consequence: inputs like `) { junk }` are accepted as a qualified rule with selector `)` (grammar leniency), not recovery. The block-mode branch is kept as defensive spec completeness; the fixtures pin the reachable consume-a-rule paths (semicolon-terminated, EOF-terminated, and the `consumed > 0` enclosing-`}` drop).
