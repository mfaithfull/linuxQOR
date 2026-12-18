# qor_textshaping golden tool

Build-time tooling that drives the unmodified reference shaper
(`qor_textshaping_reference`) and emits the baseline glyph output the
ported copy is checked against (plan D7).

## Contract

- Arguments: `[fontPath] [text]`, defaulting to a Latin sample font and
  a short string.
- Shapes the text through the kbts context API and prints each run's
  script and direction, then every glyph's id, codepoint, advance and offset.
- The full corpus, committed golden files and the drift comparison land in
  Step G; this tool establishes the harness.