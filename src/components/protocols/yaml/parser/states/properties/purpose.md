Holds the node property state classes of the YAML grammar
(test/data/yaml_grammar.md lines 629-685), split from the former
tagprops.{h,cpp} per the SplitDirectivesAndProp plan. Subfolders follow the
grammar groups and each holds at most seven class pairs: anchor (the anchor
property productions) and tag (the tag property productions and
c-ns-properties). AnchorPropertyProbeBase at this level carries the shared
anchor peeking, and TagPropertyProbeBase in the tag subfolder carries the
tag scanning and handle-table resolution; both are included directly by
their consumers.
