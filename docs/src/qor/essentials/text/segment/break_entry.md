# break_entry contract

The break entry points (qor_text_plan_3 §2.4): the public surface for driving the break
engine.

- `TS_BreakBegin` — initialise a `TS_break_state` (paragraph direction, Japanese
  line-break style, config flags, sentinel position offsets), seed the sentence-break
  last-class fields to the SOT sentinel (`QOR_PP_TS_SENTENCE_BREAK_CLASS_SOT`, since SB
  class 0 is ATerm and a zeroed state would misread the start of text — A14,
  qor_text_plan_6), start the paragraph, and force a paragraph-direction break at the
  text start when one is given.
- `TS_BreakEntireString` — begin a break state, feed every codepoint of the input
  (UTF-8 decoded via `TS_DecodeUtf8`, or UTF-32 read directly) to `TS_BreakAddCodepoint`,
  merge the popped breaks into the caller's break array (de-duplicating positions by
  OR-ing flags and recording script/direction), and fill the break-flag array and counts.
- `TS_BreakEntireStringUtf32` / `TS_BreakEntireStringUtf8` — convenience wrappers for the
  UTF-32 and UTF-8 formats.
- `TS_DecodeUtf8` — defined in this TU as part of the §4.2 codec bridge: the UTF-8
  decoder the entry points and the guesser consume. It lives in segment until the
  deferred codec consolidation rejoins the family in qor_codec; it is declared in api.h
  and exported.

Contract: all entry points are exported (marked in api.h) and are the surface ShapeBreaking
wraps. The break state is a stack local or caller-supplied; the caller supplies the break
and flag buffers. `TS_DecodeUtf8`'s presence here is deliberate and temporary (codec
bridge) and must not spread — `TS_DecodeUtf16` and `TS_EncodeUtf8` stay in shaping.