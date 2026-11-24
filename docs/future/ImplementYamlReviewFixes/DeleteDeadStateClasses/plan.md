---
Type: Plan
Title: "Delete the dead state classes"
Parent: "../plan.md"
Level: 1
Cursor: 1
Items:
  - Title: Delete the 13 dead directive classes
    Status: Atomic
    Content:
  - Title: Delete the 7 dead property classes
    Status: Atomic
    Content:
  - Title: Delete the 8 dead structure classes
    Status: Atomic
    Content:
  - Title: Delete the 13 dead flow quoted plain classes
    Status: Atomic
    Content:
---

# DeleteDeadStateClasses

Slug: `DeleteDeadStateClasses` (21 chars; no collision).

## Goal

Remove all 41 compiled-but-unreachable state classes of review §1.1 - `.h`/`.cpp` pair, `CMakeLists.txt` line, `purpose.md` row per class - with `QORTestYAML` green after each cluster.

## Context

Inherited from `../plan.md`: full scope in review §4 order; behaviour frozen here (pure deletions, fixture run must stay green); gate = build `QORTestYAML` + run `cmakebuild/test/components/protocols/yaml/Debug/QORTestYAML.exe` from its own Debug directory (CWD-relative `test/data`); `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug` after any `CMakeLists.txt` change; `purpose.md` upkeep in the same change; `// doc:` linking applies only to files *edited*, not deleted.

Parser root: `src/components/protocols/yaml/parser/states/`. Every dead class is one `.h`/`.cpp` pair (the one-class-per-file split landed); each folder holds a `purpose.md`. "Dead" = zero `new_ref<>` sites outside its own TU; the production is handled by the live inliner/probe base named below. Do **not** factor them - their logic is already duplicated into the live code; deleting is the dedup (review §2.8 dead-pair duplicates resolve here too: `ns_directive_name` ≡ `ns_directive_parameter`, `s_indent` ≡ `s_block_line_prefix`, `nb_single_text` ≡ `nb_double_text`).

Before each cluster: grep `new_ref<ClassName>` to confirm zero construction sites outside the dead cluster (a reference from another dead class is fine - e.g. `ns_plain_safe.cpp` constructs `ns_plain_safe_in`/`_out`, and all three die together); a hit from a live class means the review's census drifted - stop, keep the class, record the exception.

## Delete the 13 dead directive classes

In `states/directives/`: `ns_yaml_version`, `ns_yaml_directive` (`yamlversion/`); `ns_tag_directive`, `c_tag_handle`, `c_primary_tag_handle`, `c_secondary_tag_handle`, `c_named_tag_handle` (`tagdirective/`); `ns_tag_prefix`, `ns_global_tag_prefix`, `c_ns_local_tag_prefix` (`tagprefix/`); `ns_directive_name`, `ns_directive_parameter`, `ns_reserved_directive` (`entry/`). Superseded by `states/directives/entry/l_directive.cpp` + `TagHandleProbeBase::TagHandleAt` (`states/base/tag_handle_probe_base.{h,cpp}`; the review's `YamlEnv::PeekTagHandleAt` does not exist). Delete pairs + CMake lines + purpose rows; regenerate cmakebuild; gate green. Stop condition: 13 pairs gone, build clean, all fixtures covered, exit 0.

## Delete the 7 dead property classes

In `states/properties/`: `c_ns_tag_property`, `c_verbatim_tag`, `c_ns_shorthand_tag`, `c_non_specific_tag` (`tag/`); `ns_anchor_name`, `ns_anchor_char`, `c_ns_anchor_property` (`anchor/`). Superseded by `states/properties/tag/c_ns_properties.cpp` + `tag/`, `anchor/` probe bases + `YamlEnv::ReadProperties` (note: §1.3 lists `ReadProperties` as never called - the child `DeleteDeadPredicatesAux` verifies and removes it; do not delete it here). Gate green.

## Delete the 8 dead structure classes

In `states/structure/`: `s_separate_lines` (`separator/`); `b_l_trimmed`, `l_empty` (`linebreak/`); `s_line_prefix`, `s_indent`, `s_indent_less_or_equal`, `s_block_line_prefix`, `s_flow_line_prefix` (all five in `indent/`). Superseded by the live inliners/probe bases in `states/base/` and `states/structure/` (`separator_lines_phase_base`, `indent_shape_probe_base`, `exact_space_run_base`, `block_blank_line_probe_base`, `char_run_probe_base`) - the review's `states/base/frame_helpers.h` with `IndentAt`/`EmptyAt`/`BreakTrimLenAt` does not exist; re-locate the live shape by symbol. Keep the live `s_l_comments`, `s_b_comment`, `b_comment`, `c_nb_comment_text` comment machinery. Gate green.

## Delete the 13 dead flow quoted plain classes

In `states/flow/`: `ns_single_char`, `nb_single_char` (`quoted/single/`); `ns_double_char`, `nb_double_char` (`quoted/escape/`); `c_quoted_quote` (`quoted/escape/`); `nb_single_text`, `nb_double_text` (`quoted/scalar/`); `ns_plain_safe`, `ns_plain_safe_in`, `ns_plain_safe_out`, `ns_plain_char` (`plain/safe/`); `c_document_end`, `c_forbidden` (`states/document/affix/`). Superseded by `states/flow/quoted/{single,double,escape,scalar}/*` inliners, `states/flow/plain/*` + `states/base/plain_safe_probe_base.cpp`, `states/document/stream/l_yaml_stream.cpp` (`AtDocMarker`/`DotsMarkerAt`). Gate green; this closes §1.1 - re-grep the full 41-name census returns zero hits.
