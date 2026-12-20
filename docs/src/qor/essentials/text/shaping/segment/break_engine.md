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

## Step D conversion (declarations-only)

The 8 functions left the header as external-linkage definitions in
segment/break_engine.cpp (de-staticised: the `static` markers on the five
internal helpers drop off). The three public functions (`kbts_BreakEnd`,
`kbts_BreakAddCodepoint` and `kbts_Break`) are declared in api.h
(api.h:168-170, the single source for public declarations), so per the
declaration-ownership rule their declarations are not repeated here. The header
declares only the five internal helpers plainly and keeps the two
compile-time constants: the `KBTS__LINE_BREAK_*` priority enum (used by the
`KBTS_REQUIRED_LINE_BREAK`/`KBTS_LINE_BREAK`/`KBTS_LINE_UNBREAK` macros in the
.cpp definitions) and the `kbts__break_flush_flags` typedef/enum. The block
carries no static data tables and no allocation sites: it is pure state mutation
over the caller-supplied `kbts_break_state` (the `KBTS_BREAK`/`KBTS_BREAK2` local
macros are FlagState bit-buffering, not allocation). The in-body notes travel
verbatim with their definitions: the bracket-resolution and backwards-break-order
comments in `kbts__DoBreak`, the "@Incomplete: ET+ EN -> EN+ EN" and "Surely,
there are other edge cases" markers in `kbts__FlushDirection`, the "Super secret
cheat code for signaling end-of-text" note, the two "@Incomplete: Canonicalize
the bracket." markers, the NI-merge explanation, the Unicode-bidi digits note,
the "@Cleanup: This is the same flag code as DoLineBreak..." marker, the
"@Cleanup: This is the only time we explicitly use EX and FO" marker and the
CAUTION note about updating `ParagraphStartPosition` after
`kbts__FlushDirection`. The .cpp takes the aggregate prerequisites in ../ form:
definitions.h (the `kbts_break`/`kbts_bracket`/`kbts_break_state` types, the
`KBTS_BREAK_FLAG_*`/`KBTS_BREAK_STATE_FLAG_*`/`KBTS_DIRECTION_*`/`KBTS_SCRIPT_*`/
`KBTS_UNICODE_FLAG_*`/`KBTS_UNICODE_BIDIRECTIONAL_CLASS_*`/
`KBTS_LINE_BREAK_CLASS_*`/`KBTS_WORD_BREAK_CLASS_*`/
`KBTS_JAPANESE_LINE_BREAK_STYLE_*`/`KBTS_BREAK_CONFIG_FLAG_*` enums and the kbts
type macros), api.h (the public declarations the definitions see:
`kbts_BreakAddCodepoint`, `kbts_BreakEnd`, `kbts_Break`), core/macros.h
(`KBTS__ZERO`, `KBTS__FOR`, `KBTS__ARRAY_LENGTH`, `KBTS__IN_SET`, `KBTS__SET32`),
ucd/tables.h (the eight Unicode-property accessors and `kbts__ScriptExtensions`),
segment/classification.h (`kbts_GraphemeBreakTransition` and the
`KBTS_GRAPHEME_BREAK_STATE_*` states) and break_engine.h; engine/pipeline.h,
core/types.h and every font/ and engine/ header are not needed (the declarations
and bodies reference no pipeline/config/font/glyph-storage/sequence-lookup/GPOS
symbols — the script_shaper.cpp precedent). Added to
QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
Verified: both targets compile (break_engine.cpp is clean in both; no new
warnings), the aggregate still compiles (qor_textshaping_impl.cpp clean), the
bodies were diffed verbatim against the unmodified reference (region Ln
32069-33455; the only differences are the five de-staticisings, the three
KBTS_EXPORT removals and the one KBTS__FALLTHROUGH -> [[fallthrough]] Step B
substitution already in the port, the four pre-existing trailing-whitespace
normalisations carried from the ported header, and the line-break-priority enum
and break-flush typedef/enum now in the header), and all 20 goldens match
(reference and ported, read-only).