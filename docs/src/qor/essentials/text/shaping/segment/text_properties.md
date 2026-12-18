# segment/text_properties contract

Text-property guessing, extracted verbatim from qor_textshaping.h (plan Step C).
It answers "what script and direction is this text?" by running the break engine
over the text and taking the first script and direction breaks.

- `kbts_GuessTextProperties`: public — drive a break state over raw text (UTF-8
  decoded via `kbts_DecodeUtf8`, or UTF-32 read directly), feed codepoints to
  `kbts_BreakAddCodepoint` and pop breaks with `kbts_Break`; record the first
  `KBTS_BREAK_FLAG_SCRIPT` break's script and the first `KBTS_BREAK_FLAG_DIRECTION`
  break's direction, stopping once both are known.
- `kbts_GuessTextPropertiesUtf32` / `kbts_GuessTextPropertiesUtf8`: public —
  convenience wrappers for the UTF-32 and UTF-8 formats.

The block depends on content above the extraction point: `kbts_BreakBegin`,
`kbts_BreakAddCodepoint` and `kbts_Break` (public declarations in the aggregate;
the first two defined in segment/break_engine.h above and `kbts_BreakBegin` in
segment/break_entry.h below, reached through the declarations); `kbts_DecodeUtf8`
(public declaration; the definition follows in the aggregate); the
`kbts_break_state`/`kbts_break`/`kbts_decode` types and the `KBTS_TEXT_FORMAT_*`,
`KBTS_BREAK_FLAG_*`, `KBTS_SCRIPT_DONT_KNOW`/`KBTS_DIRECTION_DONT_KNOW` and
`KBTS_JAPANESE_LINE_BREAK_STYLE_*` enums from the public declarations; and the
zero macro from core/macros.h. It is included at its extraction point in
qor_textshaping.h and must keep compiling.