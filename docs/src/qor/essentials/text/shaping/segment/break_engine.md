# segment/break_engine contract

Break engine, extracted verbatim from qor_textshaping.h (plan Step C). It is the
core segmentation algorithm: recording break points (grapheme, word, line,
script, direction, paragraph) into a `kbts_break_state` as codepoints arrive,
plus the public surface that drives it. The classification tables it consults
live in ucd/tables.h and segment/classification.h; the one-shot entry points
live in segment/break_entry.h.

- `kbts__DoBreak`: file-internal — append a break point (position, flags,
  direction, paragraph direction, script) to the state's break list.
- `kbts__DoLineBreak`: file-internal — record effective line breaks at a
  position via `kbts__DoBreak`.
- `kbts__BreakStateStartParagraph`: file-internal — reset the state's
  paragraph-start bookkeeping (brackets, last direction, position offsets).
- `kbts__FlushDirection`: file-internal — flush pending direction/paragraph
  direction breaks when the bidirectional class changes, via `kbts__DoBreak`.
- `kbts__BreakAddCodepoint`: file-internal — the core driver (~1,100 lines):
  classify the codepoint (grapheme/word/line-break classes, script extensions,
  bidirectional class), track open brackets, apply the Japanese line-break style
  to line-break classes, and emit grapheme/word/line/script/direction/paragraph
  breaks with the `KBTS_BREAK`/`KBTS_BREAK2` macros (defined and undef'd here).
- `kbts_BreakEnd`: public — pass ASCII end-of-text (codepoint 3) to the engine
  to flush trailing state.
- `kbts_BreakAddCodepoint`: public — wrapper adding a codepoint to the engine,
  optionally ending the text.
- `kbts_Break`: public — pop the next recorded break from the state.

The block depends on content above the extraction point: the UCD lookup helpers
(`kbts__GetUnicodeBidirectionalClass`, `kbts__ScriptExtensions`,
`kbts__ScriptExtensionCount/Offset`) and break-class/transition tables from
ucd/tables.h and segment/classification.h; the break-flag, direction, script,
bidirectional-class, line-break-class and Japanese-style enums, the
`kbts_break_state`/`kbts_break`/`kbts_bracket` types and the
`KBTS_SCRIPT_*`/`KBTS_DIRECTION_*`/`KBTS_BREAK_FLAG_*`/`KBTS_LINE_BREAK_CLASS_*`/
`KBTS_JAPANESE_LINE_BREAK_STYLE_*` constants from the public declarations; and
the macro layer from core/macros.h. It is included at its extraction point in
qor_textshaping.h and must keep compiling.