Status: Good overall; the codec layer is the incomplete part

buffers - good
codec - the qor_codec module; good but incomplete: 9 of the ~120 declared pages are implemented (qor_codec.cpp,
  the Mib enum in codepagebase.h); ~110 remain, and there is no MBCS/DBCS codec logic yet
iterators - good
strings - good; will need additions as new code pages go in
shaping - port complete through Step G (see shaping/status.md): OpenType shaping, font
  loading and all segmentation; 34-case golden oracle, 50 QORTest cases
unicode - complete for its scope: UCD 18.0.0 data, codepoint property accessors, full case
  mapping, case folding, UCA collation and decimal parsing; tested