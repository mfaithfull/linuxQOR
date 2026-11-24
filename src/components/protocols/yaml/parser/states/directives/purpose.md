Holds the directive state classes of the YAML grammar
(test/data/yaml_grammar.md lines 537-627), split from the former
directives.{h,cpp} per the SplitDirectivesAndProp plan. Only the entry
subfolder remains: the %YAML, %TAG and tag-prefix productions are scanned
inline by the l-directive phase machine, so their separate state classes are
gone. DirectiveVersionProbeBase, TagHandleProbeBase and CommentLineProbeBase in
states/base carry the shared decimal-value, dotted-version, tag-handle and
comment-line scanning and are included directly by their consumers.
