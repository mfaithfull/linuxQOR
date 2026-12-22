# text_properties contract

Text-property guessing (qor_text_plan_3 §2.4): answers "what script and direction is
this text?" by running the break engine over the text and taking the first script and
direction breaks.

- `TS_GuessTextProperties` — drive a break state over raw text (UTF-8 decoded via
  `TS_DecodeUtf8`, or UTF-32 read directly), feed codepoints to `TS_BreakAddCodepoint`
  and pop breaks with `TS_Break`; record the first script break's script and the first
  direction break's direction, stopping once both are known.
- `TS_GuessTextPropertiesUtf32` / `TS_GuessTextPropertiesUtf8` — convenience wrappers for
  the UTF-32 and UTF-8 formats.
- `TS_ScriptDirection` — maps Arabic and Hebrew to RTL and every other script to LTR. A
  pure vocabulary check (Q-7) moved out of shaping's engine/script_shaper.cpp: it reads
  no shaping-internal data, so it belongs with the segment vocabulary.

Contract: all three guessers and `TS_ScriptDirection` are exported (marked in api.h). The
guess is only valid for mono-script, mono-direction input. ShapeBreaking wraps these
entry points.