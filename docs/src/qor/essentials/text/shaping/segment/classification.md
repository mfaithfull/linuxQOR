# segment/classification contract

The character classification subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). The header holds the classification enums, the syllabic-state-count
macros and the USE state enum, and declares the five state-transition tables; per
plan Step D the table definitions live in `segment/classification.cpp` as
external-linkage symbols and the header carries the matching sized `extern`
declarations. Every symbol stays internal to the module — enum-level or
external-linkage within qor::textshaping — and none is part of the exported
interface (plan Step F).

- Grapheme breaking: `kbts_grapheme_break_class` / `kbts_grapheme_break_state`
  and `kbts_GraphemeBreakTransition` — the UAX #29 break-state machine consumed
  by `kbts__BreakAddCodepoint`.
- Syllabic classification: `kbts_indic_syllabic_class` (whose enum also carries
  the Myanmar and Khmer class counts) with `kbts_IndicSyllabicTransition`,
  `kbts_MyanmarSyllabicTransition` and `kbts_KhmerSyllabicTransition`; and
  `kbts_use_syllabic_class` with the USE state enum (`KBTS_USE_STATE_s0`) and
  `kbts_UseTransition`. These drive syllable clustering in
  `kbts__BeginCluster` and USE-based reordering.

The block is a guarded transformation of the original (plan D7); it is included
at its extraction point in qor_textshaping.h and must keep compiling.