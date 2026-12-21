Status: Good overall; the codec layer is the incomplete part

buffers - good
codec - the qor_codec module; good but incomplete: 9 of the ~120 declared pages are implemented (qor_codec.cpp,
  the Mib enum in codepagebase.h); ~110 remain, and there is no MBCS/DBCS codec logic yet
iterators - good
strings - good; will need additions as new code pages go in
shaping - port complete through Step G (see shaping/status.md): OpenType shaping, font
  loading and all segmentation; 34-case golden oracle, 50 QORTest cases; the TS script
  vocabulary (TS_script/TS_script_tag + TS_ScriptTagToScript) moved to qor_unicode and is
  re-exported from shaping/definitions.h
unicode - complete for its scope: UCD 18.0.0 data, codepoint property accessors, full case
  mapping, case folding, UCA collation and decimal parsing; tested; also hosts the re-homed
  TS script vocabulary (unicode/scripts_ts.h, moved from shaping 21 Dec 2026)