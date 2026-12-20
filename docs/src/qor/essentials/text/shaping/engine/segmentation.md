# engine/segmentation contract

Text segmentation, extracted verbatim from qor_textshaping.h (plan Step C). It
owns driving the break engine over the shaping context's input and the manual
segmentation control: applying grapheme/line/script/direction breaks to the
input codepoints, matching a font to each grapheme run, and the public
manual-run API. The break engine itself (`kbts_Break`/`BreakBegin`/`BreakEnd`)
and font-interning (`kbts__InternContextFontInfo`) live elsewhere; this fragment
is the driver and the manual-segmentation surface on top of them.

- `kbts__UpdateBreaks`: file-internal — unless the context is in manual
  segmentation mode, drives `kbts_Break` over the input. For each break it
  records the break flags (and script/direction/paragraph-direction) onto the
  input codepoint at the break position, tracks the last hard line-break index,
  and on a grapheme break matches a font across the context font stack (via a
  font-coverage test over the codepoints since the last grapheme break, walking
  the stack bottom-to-top or top-to-bottom per the font-priority flag, falling
  back to the first font) and interns that font onto the previous grapheme
  break.
- `kbts_ShapeBeginManualRuns`: public — ends the current break pass, applies any
  pending breaks, and switches the context into manual-segmentation mode.
- `kbts_ShapeNextManualRun`: public — marks the start of a manual run and sets
  its direction and script.
- `kbts_ShapeEndManualRuns`: public — leaves manual-segmentation mode and
  restarts the break engine from the current input position.
- `kbts_ShapeManualBreak`: public — convenience that begins and immediately ends
  manual runs, forcing a break at the current position.

The block depends on content above the extraction point: the break engine
(`kbts_Break`, `kbts_BreakBegin`, `kbts_BreakEnd`, the `KBTS_BREAK_FLAG_*` flags
and `KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL`) and the font-coverage test
(`kbts_font_coverage_test`, `kbts_FontCoverageTestBegin/Codepoint/End`) and
`KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP` from the aggregate public
section; the context flags (`KBTS__CONTEXT_FLAG_*`), `KBTS__CONTEXT_FONTS_PER_BLOCK`
and the context-font/block/codepoint types from core/types.h; the input-codepoint
accessors (`kbts__InputCodepoint`, `kbts__InputCodepointIterator`,
`kbts__NextInputCodepoint`) from engine/input_codepoints.h;
`kbts__InternContextFontInfo` from the aggregate above the extraction point; the
loop macro from core/macros.h; and the shape-context, break, direction and
script types. It is included at its extraction point in qor_textshaping.h and
must keep compiling.

## Step D conversion (declarations-only)

The 5 functions (`kbts__UpdateBreaks`, `kbts_ShapeBeginManualRuns`,
`kbts_ShapeNextManualRun`, `kbts_ShapeEndManualRuns` and
`kbts_ShapeManualBreak`) left the header as external-linkage definitions in
engine/segmentation.cpp (de-staticised: the `static` marker on
`kbts__UpdateBreaks` drops off). The 4 public functions are declared in api.h
(api.h:67-70, the single source for public declarations), so per the
declaration-ownership rule their declarations are not repeated here; the header
declares only `kbts__UpdateBreaks` plainly and keeps nothing else — no typedefs,
no macros, no data. The block carries no static data tables and no allocation
sites: `kbts__UpdateBreaks` routes through `kbts__InputCodepoint` (its allocation
already marked in engine/input_codepoints.cpp) and
`kbts__InternContextFontInfo` (its allocation already marked in
engine/context_font.cpp), and the manual-run functions only mutate context flags.
The in-body notes (the "Strictly speaking, we do not need all of the flags..."
comment, "Try fonts, potentially break run.", "If we don't match any font, at
least use the first one." and the two-case LastGraphemeBreak comment) travel
verbatim with their definitions. The .cpp takes the aggregate prerequisites in ../
form: definitions.h (kbts_break, the KBTS_BREAK_FLAG_* flags,
KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL,
KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP, kbts_shape_context_flags,
kbts_shape_codepoint_iterator, kbts_font_coverage_test and the kbts_u32/kbts_un
type macros), api.h (the public declarations the definitions see: `kbts_Break`,
`kbts_BreakEnd`, `kbts_BreakBegin` and `kbts_FontCoverageTest*`), core/macros.h
(KBTS__FOR), engine/pipeline.h (kept for core/types.h's transitive feature-set
symbols — the utf.cpp case), core/types.h (the full kbts_shape_context with its
FontBlockSentinel/PublicFlags/LastGraphemeBreak/LastLineBreakIndex/
BreakStartIndex/ManualRunDirection/ManualRunScript members, the context-font
block/header/info types, KBTS__CONTEXT_FONTS_PER_BLOCK, the context flags and
kbts__shape_codepoint), engine/context_font.h (`kbts__InternContextFontInfo`),
engine/input_codepoints.h (`kbts__InputCodepoint`,
`kbts__InputCodepointIterator`, `kbts__NextInputCodepoint`) and
engine/segmentation.h; ucd/tables.h, segment/classification.h, every font/
header and the engine/ headers between pipeline.h and segmentation.h
(lookup_filter, script_shaper, glyph_lookup, iteration, glyph_list,
glyph_storage, shape_scratchpad, bucketed_glyphs, glyph_storage_ops,
sequence_lookup, gpos_adjust, shaper_support, gsub_substitution, driver_support,
shaping_ops, cluster, op_reader, shape_config, shape_context, variation,
glyph_storage_lifecycle, glyph_config and shape_api), core/allocator.h and
core/hash.h are not
needed (the declarations and bodies reference no UCD/classification/font/
glyph-storage/bucketed/sequence-lookup/GPOS/shaper-support/gsub/driver/
shaping-ops/cluster/op-reader/hash/shape-config/shape-context/variation/
glyph-storage-lifecycle/glyph-config/shape-api symbols — the script_shaper.cpp
precedent). `kbts_Break`/`kbts_BreakEnd` (defined in segment/break_engine.h) and
`kbts_BreakBegin` (defined in segment/break_entry.h) are public and both headers
sit after segmentation.h in the aggregate order, so neither is included; they are
reached through api.h (the shape_api.cpp case for kbts_BreakBegin). Added to
QOR_TEXTSHAPING_CONVERTED_SOURCES (shared by the library and the drift driver).
Verified: both targets compile (segmentation.cpp is clean in both; no new
warnings), the aggregate still compiles, the bodies were diffed verbatim against
the unmodified reference (region Ln 28146-28295; the only differences are the
de-staticising and the four KBTS_EXPORT removals — there are no Step B
substitutions in these bodies), and all 20 goldens match (reference and ported,
read-only).