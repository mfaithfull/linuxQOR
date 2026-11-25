# charclass

The YAML parser's character-class vocabulary: one predicate per section-5
character production that the parser actually consults, named after the
production with dashes replaced by underscores. It is the single source of
character-class truth for the parser; `YamlEnv` and the state classes ask it
rather than re-implementing a truth table.

## Contract

- Each predicate decides membership of one production's character set for a
  single code point. A predicate is present only while a caller needs it: the
  production-to-predicate mapping is not a completeness requirement, so a
  production handled inline by a state has no predicate here.
- Multi-code-point productions (`b-break` CRLF, `ns-uri-char` `%`-escapes) are
  decided on the discriminating first code point only. The caller that
  recognises the production consumes the rest of the sequence; a predicate
  never claims that a whole sequence matched.
- Predicates are pure and independent: they hold no state, make no assumption
  about position in the stream, and never call each other except where the
  grammar itself is defined that way.

## Decisions

- The parser keeps one vocabulary here rather than per-state character tests
  (ImplementYamlReviewFixes decision 2). A state that needs a class not listed
  adds it here instead of writing its own range test.
- Sets are expressed as sorted code-point range tables so a production's
  definition stays readable against the grammar document
  (`test/data/yaml_grammar.md`), which remains the authority when the two
  disagree.
