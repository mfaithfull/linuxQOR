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