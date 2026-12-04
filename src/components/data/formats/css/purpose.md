# CSS Format

The `qor_css` component: a CSS stylesheet parser and generator over a CSS
object model, mirroring the parser/generator/model shape of `qor_json`. It
parses a stylesheet into rules (qualified/style rules and generic at-rules)
whose declarations carry property name, value text, and the `!important`
flag, and regenerates CSS text from that model with canonical serialization.

Layout mirrors the json component: `model/` for the plain object-model
classes, `parser/` for the tokenizer filter and the rule-grammar states with
node adapters, `generator/` for the serialization states.

Spec sources of truth: CSS Syntax Module Level 3
(`https://drafts.csswg.org/css-syntax/`) is normative for tokenization,
parsing, and serialization; the CSS Object Model
(`https://drafts.csswg.org/cssom/`, MDN CSSOM) shapes the object model only.
