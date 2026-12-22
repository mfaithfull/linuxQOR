# break_engine contract

The break engine (qor_text_plan_3 §2.1): the core segmentation algorithm. It records
break points — grapheme, word, line, script, direction and paragraph — into a
`TS_break_state` as codepoints arrive, applying UAX #29 grapheme/word breaking and UAX
#14 line breaking with the Japanese kinsoku style. The UAX #29 sentence-boundary (SB)
machine (qor_text_plan_6, A14) is a fourth machine beside these: it is opt-in, running
only when the caller set `QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION`, and emits
`QOR_PP_TS_BREAK_FLAG_SENTENCE` breaks. It is verified junction-for-junction against
test/data/SentenceBreakTest-18.0.0.txt (UCD 18.0.0,
https://www.unicode.org/Public/18.0.0/ucd/auxiliary/SentenceBreakTest.txt).

- **Internal helpers** (declared in break_engine.h, file-internal to the module):
  `TSDoBreak` (append a break point; its flags parameter is `TS_break_flags`, uint32_t,
  because `QOR_PP_TS_BREAK_FLAG_SENTENCE = 1 << 8` does not fit a byte),
  `TSDoLineBreak` (record effective line breaks), `TSFlushDirection` (flush pending
  direction/paragraph breaks when the bidirectional class changes),
  `TSBreakSentence` (the SB rule machine: SB1..SB11 then SB998 in tr29-46 §5.1.1 order,
  with SB5 transparency and a deferred SB8 Lower-reachability lookahead) and
  `TSBreakStateStartParagraph` (reset paragraph-start bookkeeping).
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
diff is a bug, not a re-baseline. The SB machine is gated off by default, so shaping and
the goldens never see sentence breaks; a SENTENCE break leaking into shaping output would
perturb flag merging at shared positions and is a bug, not a re-baseline.