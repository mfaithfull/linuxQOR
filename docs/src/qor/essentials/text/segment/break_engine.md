# break_engine contract

The break engine (qor_text_plan_3 §2.1): the core segmentation algorithm. It records
break points — grapheme, word, line, script, direction and paragraph — into a
`TS_break_state` as codepoints arrive, applying UAX #29 grapheme/word breaking and UAX
#14 line breaking with the Japanese kinsoku style.

- **Internal helpers** (declared in break_engine.h, file-internal to the module):
  `TSDoBreak` (append a break point), `TSDoLineBreak` (record effective line breaks),
  `TSFlushDirection` (flush pending direction/paragraph breaks when the bidirectional
  class changes) and `TSBreakStateStartParagraph` (reset paragraph-start bookkeeping).
- **Public entry points** (declared in api.h, exported): `TS_BreakAddCodepoint` (the
  core driver — classifies the codepoint, tracks brackets, applies the Japanese
  line-break style, emits breaks), `TS_BreakEnd` (flush trailing state at end-of-text)
  and `TS_Break` (pop the next recorded break).

Dependencies: definitions.h (break vocabulary and types), api.h (the public
declarations), classification.h (the grapheme break transition table and states),
tables.h (the Unicode-property accessors) and break_engine.h. The engine carries no
static data tables and no allocation sites: it is pure state mutation over the
caller-supplied `TS_break_state`.

Contract: qor_textshaping's engine calls `TS_Break*` across the DLL boundary (shaping
links qor_textsegment). The break state layout is shared verbatim with shaping via
segment/definitions.h, so the goldens stay byte-identical across the seam; any golden
diff is a bug, not a re-baseline.