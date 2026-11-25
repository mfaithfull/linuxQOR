---
Session: ses_dee253cbbffewmQiNMEyhrxOHi
Prompt: 'Please continue implementing the the plan at docs\future\ImplementYamlReviewFixes\plan.md Next item is FactorLiveDuplicates (root item 4)'
#A list of files to read after compacting
Resources:
  -
#Write the session plan here to ensure it survives compacting
#Check off items as they are completed so they don't have to be rechecked
#Trust the plan
---

Plan:

  Plan: docs/future/ImplementYamlReviewFixes/FactorLiveDuplicates/plan.md (root item 4; items 0-3 landed)
  Gate: cmake --build cmakebuild --target QORTestYAML --config Debug; run cmakebuild/test/components/protocols/yaml/Debug/QORTestYAML.exe from its own Debug dir

  - [x] Land the block node chain base (BlockNodeChainBase for 4x properties->tag/anchor/alias/e-node chain)
  - [x] Unify the quoted scalar wrappers (c_single_quoted vs c_double_quoted in states/flow/quoted/scalar/)
  - [x] Extend the block header scan use (NextTextLineAt on BlockScalarLineShapeBase, now derived from BlockBlankLineProbeBase; l_nb_diff/spaced/folded_lines + l_literal_content + l_folded_content call it)
  - [x] Collapse the marker probe triplicate (YamlEnv::PeekMarkerAt is the one scan; PeekDocMarker, PeekDashSpace, DotsMarkerAt delegate)
