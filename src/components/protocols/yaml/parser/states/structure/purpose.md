Holds the section-6 structural state classes of the YAML grammar
(test/data/yaml_grammar.md lines 393-684), split from the former
foundational.{h,cpp} per the SplitStructureStates plan. Subfolders follow the
grammar groups and each holds at most seven class pairs: indent (line
prefixes), linebreak (blank lines and folds), separator (in-line and
cross-line separators), comment (comment productions). context.h carries the
EContext parameter shared by the context-parameterized productions and is
included directly by every consumer.
