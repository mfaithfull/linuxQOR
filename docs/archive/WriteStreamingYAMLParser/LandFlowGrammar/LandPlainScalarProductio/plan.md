---
Type: Plan
Title: "Land the plain scalar productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Append plain scalar classes
    Status: Atomic
    Content:
  - Title: Land the plain fixture set
    Status: Atomic
    Content:
  - Title: Run the gates on plain cluster
    Status: Atomic
    Content:
---

# Land the plain scalar productions

Slug: `LandPlainScalarProductio` - from "Land the plain scalar productions" (`the` dropped, PascalCased, 26 chars, capped at 24: tail `ns` dropped). Siblings in `../plan.md`: double-quoted, single-quoted, alias/sequence/content, flow mapping, flow pair.

## Goal

Land the 10 plain-scalar classes (grammar section 7) as part 3 of `parser/states/flow_quoted.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): scalar chain semantics per parent (D4 attach, pending property application, D3 phase-idempotent); plain termination follows the context flag (flow indicators only in flow context, `: ` / ` #` everywhere) using charclass predicates; at finish the text goes through the env's scalar-resolution (plain only: null/true/false/int/float per YAML 1.2 core schema, else string) before attach (D8); grammar range pinned 685-1164. Tolerances: root D16, D17, D14 - this cluster is large, multiple Edit-appends on the one pair are still one artifact action. Pre-swap rule (root D9): the 9 `yaml_number_*` rows run on HEAD and only go strict at/after the swap; new reject rows logged **pending**.

## Append plain scalar classes

Atomic: one artifact action (Edit-append series, D14) onto the existing pair `parser/states/flow_quoted.{h,cpp}`.

Classes (10 unique): `ns_plain_first(c)`, `ns_plain_safe(ctx)` [4 instances], `ns_plain_safe_out`, `ns_plain_safe_in`, `ns_plain_char(c)`, `ns_plain(n,ctx)` [4 instances], `nb_ns_plain_in_line(c)`, `ns_plain_one_line(c)`, `s_ns_plain_next_line(n,c)`, `ns_plain_multi_line(n,c)`. Semantics per Context.

Stop condition: 10 classes present in the pair; quoted clusters untouched.

## Land the plain fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_plain_*.yaml` (plain in flow vs block context, termination on `: `/` #`/flow indicators, folded multiline; rejects: plain starting with an indicator expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Run the gates on plain cluster

Atomic: one gate action (root D16): build (no new CMake) + both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_plain_*` rows logged pending.

## Executed (21 Nov 2026, green)

- 10 plain classes landed in `flow_quoted.{h,cpp}` part 3 (Edit-append). Fixed a latent break: the single-quoted part-2 append had left `flow_quoted.cpp` without its closing `}}}//qor::protocols::yaml`, so the TU did not compile; restored by the part-3 close.
- Build error grep empty. QORTestYAML `Covered: 82/92`: all original rows green (no regression), 8 `yaml_g_plain_*` parse rows green (served by HEAD pre-swap). QORTestJSON exit 0.
- **Pending reject rows** (dead-linked; HEAD-lenient parses them, swap at parent item 5 makes them strict): `yaml_g_plain_reserved.yaml` (reserved `@` start), `yaml_g_plain_double_colon.yaml` (value carrying `: `). Both FAIL "document parsed but expected error".
