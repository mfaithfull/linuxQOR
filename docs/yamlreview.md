# YAML Parser Review — src/components/protocols/yaml

Review axes: unused code, duplicate code, grammar conformance against the
reference grammar `test/data/yaml_grammar.md`. Method: one-pass read of every
parser source file, mechanical production-name/state-file diff, `new_ref<>`
reachability greps, and an empirical fixture probe (see §3).

Baseline at review time: 202 grammar fixtures pass; all 41 dead classes below
are **compiled** (CMakeLists lists every file on disk), so "unused" means
compiled-but-unreachable, not uncompiled.

---

## 1. Unused code

### 1.1 Dead state classes (41)

Every class below exists as a state implementation but has **zero `new_ref<>`
sites** (only self-references inside its own translation unit). The production
it models is instead handled by an inliner or probe base elsewhere.

| Cluster | Dead classes | Superseded by |
|---|---|---|
| directives (13) | `ns_yaml_version`, `ns_yaml_directive`, `ns_tag_directive`, `c_tag_handle`, `c_primary_tag_handle`, `c_secondary_tag_handle`, `c_named_tag_handle`, `ns_tag_prefix`, `ns_global_tag_prefix`, `c_ns_local_tag_prefix`, `ns_directive_name`, `ns_directive_parameter`, `ns_reserved_directive` | `states/directives/entry/l_directive.cpp` + `YamlEnv::PeekTagHandleAt` |
| properties (7) | `c_ns_tag_property`, `c_verbatim_tag`, `c_ns_shorthand_tag`, `c_non_specific_tag`, `ns_anchor_name`, `ns_anchor_char`, `c_ns_anchor_property` | `states/properties/tag/c_ns_properties.cpp` + `tag/`, `anchor/` probe bases + `YamlEnv::ReadProperties` |
| structure (8) | `s_separate_lines`, `l_empty`, `b_l_trimmed`, `s_line_prefix`, `s_indent`, `s_indent_less_or_equal`, `s_block_line_prefix`, `s_flow_line_prefix` | `states/base/*_phase_base.cpp`, `states/base/frame_helpers.h` (`IndentAt`, `EmptyAt`, `BreakTrimLenAt`) |
| flow/quoted/plain (13) | `ns_single_char`, `nb_single_char`, `ns_double_char`, `nb_double_char`, `c_quoted_quote`, `nb_single_text`, `nb_double_text`, `ns_plain_safe`, `ns_plain_safe_in`, `ns_plain_safe_out`, `ns_plain_char`, `c_document_end`, `c_forbidden` | `states/flow/quoted/{single,double}/*` inliners, `states/flow/plain/*` + `plain_probe_base.cpp`, `states/document/stream/l_yaml_stream.cpp` (`AtDocMarker`/`DotsMarkerAt`) |

All `*Base` probe classes are live. `states/value.cpp` (root) is live via
`ParserSink<value>` in `test/.../yamlreader.h`.

**Recommendation:** delete the 41 classes + their `CMakeLists.txt` entries and
per-directory `purpose.md` rows. Do **not** factor them: their logic is already
duplicated into the live inliners; deleting is the dedup (see §2). Several of
the §3 conformance bugs (alias-name, `%TAG` prefix scanning) exist only because
the dead grammar-faithful classes were left behind while live inliners drifted.

### 1.2 Dead `charclass` predicates (31 of 62)

`c_printable`, `c_byte_order_mark`, `c_literal`, `c_folded`, `c_directive`,
`c_reserved`, `b_char`, `b_as_line_feed`, `ns_ascii_letter`, `c_escape`,
`ns_esc_0`/`a`/`b`/`t`/`n`/`v`/`f`/`r`/`e`/`space`/`quote`/`slash`/`backslash`/`ns`/`_`,
`ns_esc_x8bit`/`x16bit`/`x32bit`, `c_ns_esc_char`

The escape-table productions that are live are reached through
`states/base/double_escape_frame_base.cpp`, which uses inline predicates; the
`charclass` mirrors were the original per-production port. Keep or delete only
after deciding whether the §5 production-to-predicate mapping (each production
= one function) remains the project's organizing convention — note the same
truth tables are also duplicated in `YamlEnv::IsSpace/IsEol/IsHexDigit`
(§2 rank 6).

### 1.3 Dead auxiliary code

- `model/character.h` (`Character` class): zero includes, zero uses.
- `parser/yamlparser.h`: umbrella header, no includer.
- `parser/tokens.h`: `yamlTokenNames` (line 34) unused; token kinds only.
- `YamlEnv` methods never called: `ConsumeFlowWS`, `ConsumeBlanksInline`,
  `ReadProperties`, `Context`, `Line`, `LineIndent`, `SetLineIndent`,
  `AtDashSpace`; `m_line` is write-only (its only reader `Line()` is dead).
- `yaml.cpp`: `init_yaml` placeholder with no callers.
- Per-directory `purpose.md` files contain "Not implemented:" notes that are
  now stale (e.g. document-affix/structure) — update alongside deletions.

---

## 2. Duplicate code

Ranked by (size × sites). Dead-class duplicates are listed in §1.1 and resolve
by deletion; the live factor targets are:

1. **Block node-dispatch chain, 4× ~70 lines** (~280 lines):
   `states/blocks/mapping/c_l_block_map_explicit_key.cpp`,
   `l_block_map_explicit_value.cpp`, `c_l_block_map_implicit_value.cpp`,
   `states/blocks/sequence/c_l_block_seq_entry.cpp` repeat the same
   properties→tag/anchor/alias/e-node chain. Factor into a
   `BlockNodeChainBase` (the pattern already exists for flow:
   `states/base/flow_entry_frame_base.cpp` / `flow_value_chain_base.cpp`).
2. **Flow key-entry clones, 5×49 lines**: the `ns_flow_map_key` family and the
   `ns_flow_pair_*` family are near-identical empty-key/JSON-key/YAML-key
   dispatches (`states/flow/mapping/key/*`). Factor a
   `FlowKeyEntryFrameBase`.
3. **Quoted-scalar wrappers**: `c_single_quoted` vs `c_double_quoted`
   (~85 duplicate lines), plus dead `*_single_char`/`*_double_char` text
   wrappers.
4. **Block scalar folded/spaced/literal variants**: `c_l_block_scalar.cpp`,
   `block_scalar_probe_base.cpp`, `states/blocks/scalar/lines/*` duplicate the
   indent/header scan (`BlockHeaderLenAt` exists; extend its use).
5. **`env.cpp` probe duplication**: `PeekDocMarker` (env.cpp:306),
   `PeekDashSpace` (:1081) and the private `DotsMarkerAt` (l_yaml_stream.cpp:124)
   run the same "marker at col 0 + follower check" algorithm three times.
6. **Vocabulary duplication**: `YamlEnv::IsSpace/IsEol/IsHexDigit` re-implement
   `charclass::s_white`/`b_char`/`ns_hex_digit`. Single source of truth should
   be `charclass` (or `env` delegating to it).
7. **Boilerplate**: every state ctor repeats `Enter = [this]{…}; Resume =
   [this]{…};` (grep `Resume = [this]`: 140 sites). A single protected helper
   (e.g. `State::WireRun(this)`) removes ~12 lines × 140.
8. **Dead-pair duplicates** (delete, don't factor): `ns_directive_name` ≡
   `ns_directive_parameter` (12-line diff), `s_indent` ≡ `s_block_line_prefix`
   (byte-identical), `nb_single_text` ≡ `nb_double_text`, etc.

---

## 3. Grammar non-conformance

Reference: `test/data/yaml_grammar.md`. Findings ordered by severity. "Probe"
means confirmed at runtime with a temporary grammar-legal fixture (added to
`test/data`, row in `test/components/protocols/yaml/main.cpp`, then reverted):
the fixture parses per the grammar but was rejected by the parser.

### HIGH

1. **`s-l-comments` after a directive is one line, not `l-comment*`**
   - Grammar: `l-directive ::= c-directive … s-l-comments`; `s-l-comments ::=
     ( s-b-comment | <start-of-line> ) l-comment*`. Comment/blank lines may
     follow a directive, and blank/comment lines may sit *between* directives.
   - Code: `states/directives/entry/l_directive.cpp:219-242` calls
     `CommentLineUnit` **exactly once** (comment: "exactly one comment/break
     unit ends the line"); `states/directives/entry/l_directive_document.cpp:59-72`
     then requires `---` immediately after each directive
     (`"directive document without '---'"`).
   - Effect: `%YAML 1.2\n#c\n---\nx` and blank/comment lines between directives
     are rejected. **Probe:** fixture rejected, expected parse.
   - Fix: replace the single-unit tail with the existing `l-comment*` greedy
     loop from `states/structure/separator/separator_lines_phase_base.cpp:43-59`;
     in the directive-document path, skip comment/blank lines before the
     `---` probe.

### MEDIUM

2. **Cross-line `s-separate(n,c)` inside `c-ns-properties(n,c)` breaks for all `n ≥ 1`**
   - Grammar: `s-separate(n,c) ::= … s-separate-lines(n)`; `s-separate-lines(n)
     ::= ( s-l-comments s-flow-line-prefix(n) ) | s-separate-in-line`;
     `s-flow-line-prefix(n) ::= s-indent(n) s-separate-in-line?`.
   - Code: `states/properties/tag/c_ns_properties.cpp:77` consumes the whole
     `s_white` run of the next content line *before* the indent check at
     :95-103, so `sp = RunLenAt(s_space)` is always 0 and `sp < n → return 0`
     fires for every `n ≥ 1`. Only the document-level (`n == 0`) case works.
   - Effect: grammar-valid cross-line tag↔anchor properties under block
     collections are rejected, e.g. `a: !t\n  &b v`. **Probe:** fixture
     rejected, expected parse.
   - Fix: measure the content-line indent (`IndentAt`) *before* consuming
     white; the live `s_flow_line_prefix` mirror in `states/base/` already has
     the correct shape.

3. **Alias-name token contradicts `ns-anchor-name` and the anchor registration path**
   - Grammar: `ns-anchor-char ::= ns-char - c-flow-indicator`; `:` is *not* a
     flow indicator, `[`/`{` are.
   - Code: `parser/env.cpp:962-964` `ReadNameToken` with `AliasStop` stops at
     `:` (so `*a:b` reads name `a`) and does **not** stop at `[`/`{` (so `*a[b]`
     over-extends); control chars other than white are accepted into the name.
     The registration path (`states/properties/anchor/anchor_property_probe_base.cpp:11-13`)
     is grammar-faithful (`ns_char && !c_flow_indicator`), so `&a:b` stores
     anchor `a:b` while `*a:b` looks up `a` → unresolved alias → `Serious`.
   - Effect: anchors whose names contain `:` cannot be aliased. **Probe:**
     `{a: &a:b 1, b: *a:b}` rejected, expected parse.
   - Fix: one shared `AnchorStop` predicate (stop at white, `[`, `{`, `}`, `,`,
     EOS) used by both the registration scan and `ReadAlias`.

### LOW

4. **No reserved-directive fallback on classification failure** —
   `l_directive.cpp:64-68` classifies by directive name and throws on a bad
   version/handle (:84, :95, :124, :141); the grammar's
   `l-directive ::= % ( yaml-directive | tag-directive | reserved-directive )`
   would match `%YAML foo`, `%TAG foo`, `%TAG !x` as *reserved directives*
   (legal, warn-and-continue). Currently they are hard errors.
5. **`%` URI escapes never validated** — `charclass::ns_uri_char`
   (charclass.cpp:300-317) documents that callers match the two hex digits
   after `%`, but no caller does: verbatim tag `tag/property_probe_base.cpp:93`,
   shorthand suffix `:35`, `%TAG` prefix `l_directive.cpp:160`. `!<%zz>`,
   `!foo%zz`, `%TAG !x %zz` are accepted where the grammar requires
   `'%' ns-hex-digit{2}`.
6. **`ns-global-tag-prefix` first-character rule** — `l_directive.cpp:160`
   scans `%TAG` prefixes with `ns_uri_char` (which includes `,[]{}`); the
   grammar requires the first char to be `ns-tag-char`, so `%TAG ! !,x` is
   accepted where it should classify as a reserved directive.
7. **Reserved-directive line end** — `l_directive.cpp:229-235`: when the
   single `CommentLineUnit` match fails, kinds 0/1 throw but kind 2 (reserved)
   silently tolerates content after the directive with no line break, against
   the mandatory `s-l-comments` tail. (Corroborated independently by the
   char/flow and block/doc audits.)
8. **Mid-stream BOM (informational)** — `l_yaml_stream.cpp:145-147,168-173`
   throws on a mid-stream BOM; the grammar document's `l-yaml-stream` tail
   literally contains an alternative `| c-byte-order-mark`. This is a
   deliberate, spec-intended deviation (c-forbidden) and matches fixture
   `yaml_g_doc_forbidden_bom`; call it out in the grammar document instead.

### Conformance notes (not code bugs against the stated reference)

- The grammar document's `nb-json ::= x09 | [x20-x10FFFF]` accepts C1 controls
  (x80-x84, x86-x9F) that YAML 1.2.2 excludes; `charclass::nb_json` matches
  the document exactly — flag as a doc bug (`test/data/yaml_grammar.md`), not
  a code bug.
- The grammar document's `c_flow_indicator` includes `,` (c-collect-entry);
  real YAML 1.2.2 excludes `,` from flow indicators. Code matches the doc;
  the doc deliberately differs.

### Verified conforming (no findings)

- §7 flow: sequence/mapping/pair/entry dispatch incl. context parameterization
  (FLOW-IN/OUT, KEY), trailing commas, `PairAhead`, separate-value
  `!≠ns-plain-safe` lookahead, adjacent-value without lookahead, JSON-node
  separator rule, 1024-char implicit-key limit (`ns_s_implicit_yaml_key.cpp:34`,
  `c_s_implicit_json_key.cpp:32`).
- §5/§7 scalars: full 20-production `c-ns-esc-char` table
  (`base/double_escape_frame_base.cpp:94-123`), escaped-break rejection via
  `s-double-escaped`, `x/u/U` hex counting, `''` doubling in single-quoted,
  folding (`s-double-break`, `s-double-escaped`, `s-flow-folded`),
  one-line/multi-line dispatch.
- §8: literal/folded/spaced block scalars, all four chomping rules,
  same-lines/diff-lines folding, block mapping/sequence frames, compact
  mappings/sequences, explicit-key `:`-at-column rule, dash-space lookahead,
  `DocumentScope` reset.
- §9: document prefix/suffix, `c-directives-end`,
  `l_explicit_document.cpp:35-101` vs grammar 1536-1544, bare-document
  phases matching the `s-l+block-node(-1,BLOCK-IN)` decomposition,
  `l-yaml-stream` loop structure.

---

## 4. Suggested work order

1. Delete the 41 dead classes + dead predicates + dead `env`/model/tokens
   helpers (§1) — pure deletions, fixture run must stay green.
2. Fix the three probe-confirmed non-conformances (§3.1-3) and *keep* their
   probe fixtures as permanent regression rows (`yaml_g_*` names, expected
   `parse`).
3. Add `ns_uri_char` `%XX` validation at the three call sites (§3.5) and the
   `%TAG` prefix first-char rule (§3.6); fold §3.4/§3.7 into the same
   `l_directive.cpp` change (all four are directive-classification paths).
4. Only after the tree is lean, factor the live duplicates (§2.1-4) onto the
   existing base-class pattern; then collapse the ctor boilerplate (§2.7).
5. Grammar-document edits (C1 controls in `nb-json`, mid-stream BOM
   alternative, `,` in `c_flow_indicator`) to match implemented, spec-correct
   behavior.
