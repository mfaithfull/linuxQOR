# definitions contract

definitions.h is the segment-owned type vocabulary (qor_text_plan_3 §2.2). It carries no
bodies and needs no `.cpp`: it declares the enums, typedefs and struct definitions that
the break engine, the classification machines, the tables and the entry points depend on.
It is the lowest layer of the segment type system.

Contents:

- **Break vocabulary** — break flags, break-state and break-config flags, text format,
  the Japanese line-break style, direction and orientation, and the break, bracket and
  break-state structs.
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
value by ShapeBreaking — it crosses the DLL boundary by value, so any change to its layout
is a bug, not a re-baseline. The re-export is load-bearing: shaping's existing call sites
resolve these names unqualified through shaping/definitions.h, which includes this header.