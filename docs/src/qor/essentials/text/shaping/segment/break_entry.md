# segment/break_entry contract

Break entry points, extracted verbatim from qor_textshaping.h (plan Step C). The
public surface for driving the break engine: begin a break state, or break an
entire string in one shot.

- `kbts_BreakBegin`: public — initialise a `kbts_break_state` (memset, paragraph
  direction, Japanese line-break style, config flags, sentinel position offsets),
  start the paragraph via `kbts__BreakStateStartParagraph`, and force a
  paragraph-direction break at the text start when one is given.
- `kbts_BreakEntireString`: public — begin a break state, feed every codepoint of
  the input (UTF-8 decoded via `kbts_DecodeUtf8`, or UTF-32 read directly) to
  `kbts_BreakAddCodepoint`, merge the popped breaks into the caller's break array
  (de-duplicating positions by OR-ing flags and recording script/direction), and
  fill the break-flag array and counts.
- `kbts_BreakEntireStringUtf32` / `kbts_BreakEntireStringUtf8`: public —
  convenience wrappers for the UTF-32 and UTF-8 formats.

The block depends on content above the extraction point: `kbts__BreakStateStartParagraph`
and `kbts__DoBreak` (segment/break_engine.h), `kbts_BreakAddCodepoint` and
`kbts_Break` (public declarations; definitions in segment/break_engine.h above),
`kbts_DecodeUtf8` (public declaration; the definition follows in the aggregate);
the `kbts_break_state`/`kbts_break`/`kbts_break_flags`/`kbts_decode` types and
the `KBTS_DIRECTION_COUNT`, `KBTS_BREAK_FLAG_*`, `KBTS_TEXT_FORMAT_*`,
`KBTS_JAPANESE_LINE_BREAK_STYLE_*` enums from the public declarations; the zero
macro from core/macros.h; and `std::memset` from <cstring>. It is included at
its extraction point in qor_textshaping.h and must keep compiling.