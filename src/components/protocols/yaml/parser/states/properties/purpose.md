Holds the node property state classes of the YAML grammar
(test/data/yaml_grammar.md lines 629-685), split from the former
tagprops.{h,cpp} per the SplitDirectivesAndProp plan. The tag subfolder
holds c-ns-properties, the single live property state: the grammar's
standalone anchor and tag property productions are recognised inline, so
they have no state classes of their own. AnchorPropertyProbeBase at this
level carries the shared anchor peeking, and TagPropertyProbeBase in the
tag subfolder carries the tag scanning and handle-table resolution; both
are included directly by their consumers.
