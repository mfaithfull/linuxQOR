# definitions contract

definitions.h is the segment-owned type vocabulary (qor_text_plan_3 §2.2). It carries no
bodies and needs no `.cpp`: it declares the enums, typedefs and struct definitions that
the break engine, the classification machines, the tables and the entry points depend on.
It is the lowest layer of the segment type system.

Contents:

- **Break vocabulary** — break flags, break-state and break-config flags, text format,
  the Japanese line-break style, direction and orientation, and the break, bracket and
  break-state structs. `QOR_PP_TS_BREAK_FLAG_SENTENCE = 1 << 8` (A14, qor_text_plan_6)
  is the sentence-break flag; it is deliberately not part of `QOR_PP_TS_BREAK_FLAG_ANY`
  (which already excludes PARAGRAPH_DIRECTION and MANUAL), and the sentence machine runs
  only under `QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION = 2`.
- **Sentence-break vocabulary (A14)** — `TS_sentence_break_class` (the 15 UAX #29
  Sentence_Break property ordinals, mirroring qor_unicode's `ucd_sb_names` order so
  `TSGetUnicodeSentenceBreakClass` returns the class value directly, plus a `SOT = 0xFF`
  start-of-text sentinel because SB class 0 is ATerm and a memset-zeroed state would
  otherwise misread the first codepoint's predecessor), `TS_sentence_break_chain`
  (position within an "SATerm Close* Sp*" run: NONE/TERM/CLOSE/SP), and the SB
  bookkeeping fields of `TS_break_state` — `LastSentenceBreakClass{,2}` (SB5-collapsed
  previous classes), `SentenceBreakChain{,IsATerm}` and the deferred-SB8 pair
  `SentenceBreakSB8Pending`/`SentenceBreakSB8Position`. `TS_BreakBegin` seeds the
  last-class fields to SOT.
- **Classification vocabulary** — grapheme break class/state, the Indic/Myanmar/Khmer
  syllabic classes, the USE class and the USE state enum.
- **Unicode property vocabulary** — unicode joining type, unicode flags, bidirectional
  class, line-break and word-break classes.
- **Script vocabulary re-export** — the script tag/script enums and `TS_ScriptTagToScript`
  are not declared here; they live in qor_unicode (unicode/scripts_ts.h) and are
  re-exported with `using` / C++20 `using enum` so segment call sites see them
  unqualified. The ordinal `TS_script` and qor_unicode's UCD-faithful `script` coexist by
  design; consolidation is deferred.

Contract: the types moved verbatim from qor_textshaping so both DLLs agree on their
layout. `TS_break_state` is embedded by value in shaping's `TS_shape_context` and held by
value by ShapeBreaking — it crosses the DLL boundary by value, so its layout must agree on
both sides of the seam; a layout that diverges across the seam is a bug, not a
re-baseline. The A14 sentence fields extend `TS_break_state`, but both DLLs rebuild from
this one shared header, so the seam stays in agreement and the goldens confirm shaping
output is unchanged (SB is opt-in and shaping never enables it). The re-export is
load-bearing: shaping's existing call sites resolve these names unqualified through
shaping/definitions.h, which includes this header.