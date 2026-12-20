# qor_textshaping UCD gap analysis

Step E3 reference-only companion to the equivalence sweep (Shaping_StepE_design.md
sections 3 and 7). The sweep reports rule gaps for the re-indexed bucket-A enums —
UCD values that map to more than one KBTS value — but not which codepoints sit in
each gap. This tool enumerates them so E3 can decide, per gap, whether the KBTS
table is a rule recoverable from qor_unicode data (substitute) or KBTS-specific /
stale data (keep and document).

## Contract

- Reference-only: never linked into the shipped `qor_textshaping`. It compiles the
  ported table TU itself, because the ported copy exports nothing (same as the sweep).
- For each re-indexed enum (WORD_BREAK, LINE_BREAK, BIDI_CLASS) it sweeps
  0x0..0x10FFFF and prints the full UCD -> KBTS mapping: consistent entries as one
  line each, and each rule gap expanded per KBTS value with:
  - the codepoint ranges (compressed, capped at 100 per bucket);
  - the unassigned (Cn) count — the probe for "KBTS classified codepoints UCD
    leaves at the @missing default";
  - the general-category and script histograms — the probe for a property-based
    rule (e.g. a punctuation or mark split, or a script split).
- A probe table prints a fixed set of known codepoints (ALetter, an Extended-
  Pictographic candidate, ZWJ, an unassigned codepoint, the EURO SIGN, the
  Hebrew/Leibnitzian divergence codepoints, NBSP, ONE DOT LEADER, brackets,
  quotes) with their GC, script and the three re-indexed accessor pairs.
- Output is a work order, not a gate: the gate remains the sweep's report plus the
  golden corpus (run-level). The tool writes nothing.