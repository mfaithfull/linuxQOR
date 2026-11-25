---
Type: Plan
Title: "Delete dead predicates and aux code"
Parent: "../plan.md"
Level: 1
Cursor: 4
Items:
  - Title: Delete the 31 dead charclass predicates
    Status: Atomic
    Content:
  - Title: Delegate env vocabulary to charclass
    Status: Atomic
    Content:
  - Title: Delete the dead YamlEnv methods
    Status: Atomic
    Content:
  - Title: Delete dead model parser and tokens aux
    Status: Atomic
    Content:
---

# DeleteDeadPredicatesAux

Slug: `DeleteDeadPredicatesAux` (23 chars; no collision).

## Goal

Remove the 31 dead `charclass` predicates (review §1.2), the never-called `YamlEnv` methods and `m_line`, and the dead auxiliary code of §1.3 - with `charclass` as the single vocabulary source (decision 2) - and keep `QORTestYAML` green.

## Context

Inherited from `../plan.md`: behaviour frozen (pure deletions + delegation with identical truth tables); gate = build `QORTestYAML` + run from its own Debug directory; cmake regen after `CMakeLists.txt` changes; `purpose.md` upkeep in the same change; `// doc:` line + contract doc for every edited source file (`parser/charclass.cpp`, `parser/charclass.h`, `parser/env.cpp`, `parser/env.h`, `parser/tokens.h`, `yaml.cpp`, and any other file touched).

Runs after `../DeleteDeadStateClasses/plan.md` - the dead state classes that were the predicates' only callers are already gone. Predicates are dead = zero callers after that deletion; re-grep each name in `src/components/protocols/yaml/` before removing its declaration + definition.

## Delete the 31 dead charclass predicates

From `parser/charclass.{h,cpp}` (verified 24 Nov 2026 by zero-caller grep over all 62 declarations - the review's shorthand `ns_esc_0`/`a`/`b`/... names do not exist in the code; these are the actual identifiers): `c_printable`, `c_byte_order_mark`, `c_literal`, `c_folded`, `c_directive`, `c_reserved`, `b_char`, `b_as_line_feed`, `ns_ascii_letter`, `c_escape`, `ns_esc_null`, `ns_esc_bell`, `ns_esc_backspace`, `ns_esc_horizontal_tab`, `ns_esc_line_feed`, `ns_esc_vertical_tab`, `ns_esc_form_feed`, `ns_esc_carriage_return`, `ns_esc_escape`, `ns_esc_space`, `ns_esc_double_quote`, `ns_esc_slash`, `ns_esc_backslash`, `ns_esc_next_line`, `ns_esc_non_breaking_space`, `ns_esc_line_separator`, `ns_esc_paragraph_separator`, `ns_esc_8_bit`, `ns_esc_16_bit`, `ns_esc_32_bit`, `c_ns_esc_char`. The live escape productions stay inline in `states/base/double_escape_frame_base.cpp`. Decision 2: the production-to-predicate mapping is no longer the convention; `charclass` keeps only predicates with live callers. Gate green.

## Delegate env vocabulary to charclass

Review §2.6: make `YamlEnv::IsSpace`, `IsEol`, `IsHexDigit` delegate to `charclass::s_white`, `b_char`, `ns_hex_digit` instead of re-implementing the truth tables. `b_char` was deleted by the previous item - if `IsEol` needs it, keep `b_char` (and `b_as_line_feed` only if a caller exists) and record the exception; single source of truth wins over the 31-name census. Behaviour identical: fixture count and results unchanged. Gate green.

## Delete the dead YamlEnv methods

From `parser/env.{h,cpp}`: `ConsumeFlowWS`, `ConsumeBlanksInline`, `ReadProperties`, `Context`, `Line`, `LineIndent`, `SetLineIndent`, `AtDashSpace`; remove `m_line` (write-only - its only reader `Line()` is dead). Verify each with a zero-caller grep first; §1.1 cites `ReadProperties` as the properties-cluster superseder, so if `c_ns_properties.cpp` or a probe base calls it, keep it and record. Gate green.

## Delete dead model parser and tokens aux

- Delete `model/character.h` (zero includes, zero uses) and its CMake/purpose rows if listed.
- Delete `parser/yamlparser.h` (umbrella header, no includer) - confirm `test/.../yamlreader.h` includes `states/value.h` directly, not the umbrella.
- `parser/tokens.h`: delete `yamlTokenNames` (line ~34), keep the token kinds.
- `yaml.cpp`: delete the `init_yaml` placeholder (no callers) - check `qor_yaml.cpp` for a registration reference first.
- Update every touched folder's `purpose.md` stale "Not implemented:" notes (review §1.3). Gate green; §1 census then fully closed.
