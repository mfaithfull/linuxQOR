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

## Step D conversion (declarations-only)

The 4 functions left the header as external-linkage definitions in
segment/break_entry.cpp. There is no de-staticising: all four were already plain
in the port (KBTS_EXPORT gone in Step B). All four are public (declared in
api.h:167 and api.h:171-173, the single source for public declarations), so per
the declaration-ownership rule their declarations live in api.h and are not
repeated here; the header therefore declares nothing and keeps an empty namespace
block — the tenth subsystem header to end up with no declarations (font/
glyph_lookup.h, engine/shape_scratchpad.h, engine/shape_context.h,
engine/shape_api.h, engine/shape_variation.h, font/blob_place.h, font/info.h,
font/lifecycle.h and segment/text_properties.h were the first nine). The block
carries no static data tables and no allocation sites: the break state is a stack
local, the memset calls are not allocation, and the caller supplies the break and
flag buffers. The in-body notes ("@Speed: Clearing all the brackets isn't great.",
"Force a direction break at the start of the text.", "These should be
out-of-bounds while the buffers haven't filled up." and "@Speed: Binary search!")
travel verbatim with their definitions. kbts_BreakBegin's signature is
single-line; the three multi-line signature continuations (kbts_BreakEntireString
and its two wrappers) were re-aligned to the de-prefixed signature (first-
parameter alignment, 28/33/32 spaces; the reference's continuations sat at
40/45/44). The .cpp takes the aggregate prerequisites in ../ form: definitions.h
(the `kbts_break_state`/`kbts_break`/`kbts_break_flags`/`kbts_decode` types, the
`KBTS_DIRECTION_COUNT`/`KBTS_BREAK_FLAG_*`/`KBTS_TEXT_FORMAT_*`/
`KBTS_JAPANESE_LINE_BREAK_STYLE_*` enums and the kbts type macros), api.h (the
public declarations the definitions see: the four `kbts_Break*` entry points,
`kbts_BreakAddCodepoint`, `kbts_Break` and `kbts_DecodeUtf8`), core/macros.h
(`KBTS__ZERO`, `KBTS__MAX`), segment/break_engine.h (`kbts__BreakStateStartParagraph`
and `kbts__DoBreak` — the two internal helpers kbts_BreakBegin calls, declared in
the header above break_entry.h in the aggregate order) and break_entry.h;
engine/pipeline.h, core/types.h, ucd/tables.h, segment/classification.h, every
font/ and engine/ header and the later codec/core headers are not needed (the
declarations and bodies reference no pipeline/config/UCD/classification/font/
glyph-storage symbols — the script_shaper.cpp precedent). `kbts_DecodeUtf8` is
defined in codec/utf.h below break_entry.h in the aggregate order, so it is not
included and is reached through api.h (the shape_api.cpp case). `std::memset` is
available through the include chain without an explicit <cstring> (the
core/allocator.cpp precedent). Added to QOR_TEXTSHAPING_CONVERTED_SOURCES (shared
by the library and the drift driver). Verified: both targets compile, the
aggregate still compiles, the bodies were diffed verbatim against the unmodified
reference (region Ln 33539-33698; the only differences are the four KBTS_EXPORT
removals, the two KBTS_MEMSET -> std::memset Step B substitutions and the three
continuation re-alignments — all intended or pre-existing), and all 20 goldens
match (reference and ported, read-only).

The block depends on content above the extraction point: `kbts__BreakStateStartParagraph`
and `kbts__DoBreak` (segment/break_engine.h), `kbts_BreakAddCodepoint` and
`kbts_Break` (public declarations; definitions in segment/break_engine.h above),
`kbts_DecodeUtf8` (public declaration; the definition follows in the aggregate);
the `kbts_break_state`/`kbts_break`/`kbts_break_flags`/`kbts_decode` types and
the `KBTS_DIRECTION_COUNT`, `KBTS_BREAK_FLAG_*`, `KBTS_TEXT_FORMAT_*`,
`KBTS_JAPANESE_LINE_BREAK_STYLE_*` enums from definitions.h; the `KBTS__ZERO` and
`KBTS__MAX` macros from core/macros.h; and `std::memset`. It is included at its
extraction point in qor_textshaping.h and must keep compiling.