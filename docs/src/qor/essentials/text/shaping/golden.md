# qor_textshaping golden tool

Build-time tooling that drives the unmodified reference shaper
(`qor_textshaping_reference`) and emits the baseline glyph output the
ported copy is checked against (plan D7).

## Contract

- Arguments: `[fontPath] [text]`, defaulting to a Latin sample font and
  a short string. `text` is either a literal or the path to a UTF-8 file
  (`ReadTextOrLiteral`): script runs do not survive the Windows ANSI argv
  boundary, so the corpus passes them as files.
- Shapes the text through the kbts context API and prints each run's
  script and direction, then every glyph's id, codepoint, advance and offset.
- The corpus is committed under `test/data/goldens/` (sample fonts over
  representative text runs, enumerated in `corpus.tsv`; see its README); the
  drift comparison becomes a QORTest case in Step G.