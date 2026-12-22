# classification contract

The character classification subsystem (qor_text_plan_3 §2.1): the machines that decide
where grapheme clusters and syllable clusters begin and end.

- **Grapheme breaking** — `TS_grapheme_break_class` / `TS_grapheme_break_state` and
  `TS_GraphemeBreakTransition`: the UAX #29 break-state machine consumed by
  `TS_BreakAddCodepoint`. `TS_GraphemeBreakTransition` is segment-internal (only the
  break engine reads it) and is not exported.
- **Syllabic classification** — `TS_indic_syllabic_class` (whose enum also carries the
  Myanmar and Khmer class counts) with `TS_IndicSyllabicTransition`,
  `TS_MyanmarSyllabicTransition` and `TS_KhmerSyllabicTransition`; and
  `TS_use_syllabic_class` with the USE state enum (`TS_use_state_enum`) and
  `TS_UseTransition`. These drive syllable clustering in shaping's engine/cluster.cpp.

Cross-DLL boundary: the four syllabic/USE transition tables are syllabic-clustering data
owned by shaping's engine but physically living here, so they carry
`qor_pp_module_interface(QOR_TEXTSEGMENT)`. A dllimport data array is not reachable
across the DLL boundary by reference (MSVC emits a plain, non-`__imp_` reference), so
shaping's cluster.cpp reads them through the accessor functions declared in api.h —
`TSGetIndicSyllabicTransitionEntry`, `TSGetMyanmarSyllabicTransitionEntry`,
`TSGetKhmerSyllabicTransitionEntry` and `TSGetUseTransitionEntry` — defined in this TU.

Re-export: shaping/definitions.h includes this header and re-exports the classification
enums and states (`using` / `using enum`), so shaping call sites see the types
unqualified. Known wart: a future split of classification.h (grapheme → segment,
syllabic → shaping) would be cleaner ownership; not done here.