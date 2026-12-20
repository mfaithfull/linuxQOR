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

## Step D conversion (declarations-only)

The 3 functions left the header as external-linkage definitions in
segment/text_properties.cpp. There is no de-staticising: all three were already
plain in the port (KBTS_EXPORT gone in Step B). All three are public (declared in
api.h:163-165, the single source for public declarations), so per the
declaration-ownership rule their declarations live in api.h and are not repeated
here; the header therefore declares nothing and keeps an empty namespace block —
the ninth subsystem header to end up with no declarations (font/glyph_lookup.h,
engine/shape_scratchpad.h, engine/shape_context.h, engine/shape_api.h,
engine/shape_variation.h, font/blob_place.h, font/info.h and font/lifecycle.h were
the first eight). The block carries no static data tables and no allocation sites:
the bodies are pure break-engine state mutation over the stack-local
`kbts_break_state`, with no in-body notes to travel. All three signatures are
single-line, so no continuation re-alignment is needed. The .cpp takes the
aggregate prerequisites in ../ form: definitions.h (the
`kbts_break_state`/`kbts_break`/`kbts_decode` types, the `KBTS_TEXT_FORMAT_*`/
`KBTS_BREAK_FLAG_*`/`KBTS_SCRIPT_DONT_KNOW`/`KBTS_DIRECTION_DONT_KNOW`/
`KBTS_JAPANESE_LINE_BREAK_STYLE_*` enums and the kbts type macros), api.h (the
public declarations the definitions see: the three `kbts_GuessTextProperties*`,
`kbts_BreakBegin`, `kbts_BreakAddCodepoint`, `kbts_Break` and `kbts_DecodeUtf8`)
and text_properties.h; core/macros.h, engine/pipeline.h, core/types.h,
ucd/tables.h, segment/classification.h, segment/break_engine.h, every font/ and
engine/ header and every later segment/codec/core header are not needed (the
bodies reference no macro/pipeline/config/UCD/classification/font/glyph-storage/
break-engine-internal symbols — the script_shaper.cpp precedent).
`kbts_BreakBegin` (defined in segment/break_entry.h below text_properties.h) and
`kbts_DecodeUtf8` (defined in codec/utf.h below text_properties.h) are public and
reached through api.h (the shape_api.cpp case); `kbts_BreakAddCodepoint`/`kbts_Break`
are defined in segment/break_engine.h above text_properties.h but are public, so
they too are reached through api.h. Added to
QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
Verified: both targets compile, the aggregate still compiles, the bodies were
diffed verbatim against the unmodified reference (region Ln 33457-33537; the only
difference is the three KBTS_EXPORT removals — pre-existing from Step B), and all
20 goldens match (reference and ported, read-only).

The block depends on content above the extraction point: `kbts_BreakBegin`,
`kbts_BreakAddCodepoint` and `kbts_Break` (public declarations in the aggregate),
`kbts_DecodeUtf8` (public declaration; the definition follows in the aggregate),
the `kbts_break_state`/`kbts_break`/`kbts_decode` types and the
`KBTS_TEXT_FORMAT_*`, `KBTS_BREAK_FLAG_*`, `KBTS_SCRIPT_DONT_KNOW`/
`KBTS_DIRECTION_DONT_KNOW` and `KBTS_JAPANESE_LINE_BREAK_STYLE_*` enums from
definitions.h, and no macros from core/macros.h. It is included at its extraction
point in qor_textshaping.h and must keep compiling.