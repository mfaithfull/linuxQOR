Status: Good overall; the codec layer is the incomplete part

buffers - good
codec - the qor_codec module; good but incomplete: 9 of the ~120 declared pages are implemented (qor_codec.cpp,
  the Mib enum in codepagebase.h); ~110 remain, and there is no MBCS/DBCS codec logic yet
iterators - good
strings - good; string-level case folding, collation and normalization added (qor_text_plan_5 A1/A3/A4):
  CaseFolded/CaselessEquals, CollationKey/CollationCompare, and Normalize via the exported NormalizeCodePoints
  driver, all driven by qor_unicode which qor_text already links; string-level titlecase added (qor_text_plan_7
  A2): ToTitle/ToTitle(locale) via the exported TitleCaseMapping driver, consuming the qor_textsegment UAX #29
  WB machine and FullCaseMapping's TITLE direction (whole-string context for Final_Sigma); string-level word
  segmentation and line breaking added (qor_text_plan_8a A6/A7): Words()/BreakLines() via the exported
  WordBreakPositions/LineBreakPositions/IsWordToken drivers (segmentation.h), consuming the qor_textsegment
  UAX #29/#14 machines; Words() filters to letter/digit-bearing tokens and is wrong for CJK until B1 lands;
  width-aware line fitting gap closed by DisplayWidth() (A11-D3, cell-width model over the raw
  East_Asian_Width), the greedy fitting itself deferred;
  string-level grapheme segmentation added (qor_text_plan_8b A5):
  Graphemes() via the exported GraphemeBreakPositions driver (segmentation.h), consuming the qor_textsegment
  UAX #29 GCB machine; a cluster may span several codepoints, there is no token filtering, and clustering is
  script-independent (no A6-style CJK dictionary caveat; CR+LF is one cluster per GB2); the codepoint-aware
  iterators are untouched (their distance is pointer-distance by design, D165); string-level
  script/direction detection and raw East_Asian_Width added (qor_text_plan_9 A8/A11): Script()/Direction() via
  the exported GuessTextProperties driver and EastAsianWidths() via the exported EastAsianWidths driver
  (textproperties.h), the guesser is mono-script first-strong (DONT_KNOW for CJK/Hangul direction, digits-only
  script), Direction() is a base-direction guess not UAX #9, and the raw six-value width restores what
  eastasian_width() collapses; DisplayWidth() (A11-D3) sums the raw widths into a monospace cell count
  (W/F -> 2, else 1), closing the A7 width-aware fitting gap; will need additions as new code pages go in
bidi - new module (raised 22 Dec 2026, qor_text_plan_4 D-2): UAX #9 (tr9-52) bidirectional
  resolution — paragraph level, explicit direction control, weak/neutral/isolate resolution,
  implicit levels, reordering and codepoint mirroring (namespace qor::bidi, DLL qor_bidi); links
  qor_unicode only and nothing links back except the test executable
segment - new module (carved from shaping 22 Dec 2026, qor_text_plan_3 D-1): the UAX #29/#14
  break engine, grapheme/syllabic classification machines, text-property guesser and
  segmentation tables (namespace qor::textsegment, DLL qor_textsegment); qor_textshaping
  links it and qor_text links it as the String-level segmentation seam. Sentence
  segmentation (A14, qor_text_plan_6) added 22 Dec 2026: the opt-in UAX #29 SB machine,
  conformance-tested against SentenceBreakTest-18.0.0.txt
shaping - port complete through Step G (see shaping/status.md): OpenType shaping and font
  loading (segmentation moved to qor_textsegment); 34-case golden oracle; the TS script
  vocabulary (TS_script/TS_script_tag + TS_ScriptTagToScript) moved to qor_unicode and is
  re-exported from shaping/definitions.h
unicode - complete for its scope: UCD 18.0.0 data, codepoint property accessors, full case
  mapping, case folding, UCA collation and decimal parsing; tested; also hosts the re-homed
  TS script vocabulary (unicode/scripts_ts.h, moved from shaping 21 Dec 2026)