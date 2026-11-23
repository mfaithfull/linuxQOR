Holds the directive state classes of the YAML grammar
(test/data/yaml_grammar.md lines 537-627), split from the former
directives.{h,cpp} per the SplitDirectivesAndProp plan. Subfolders follow the
grammar groups and each holds at most seven class pairs: entry (l-directive
and the directive name/parameter productions), yamlversion (%YAML directives
and dotted versions), tagdirective (%TAG directives and tag handles),
tagprefix (tag prefix productions). DirectiveVersionProbeBase in states/base
carries the shared decimal-value and dotted-version scanning and is included
directly by its consumers.
