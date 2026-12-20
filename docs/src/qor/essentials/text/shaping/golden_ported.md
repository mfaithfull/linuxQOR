# golden_ported contract

Drift driver for the ported qor_textshaping implementation (plan Step D / D7).

It compiles the ported implementation sources and emits the same glyph-sequence,
cluster and position output as the reference golden tool (`golden.cpp`), so the
port can be checked against the committed goldens under `test/data/goldens/` at
every transformation stage. It mirrors `golden.cpp`'s input contract exactly,
including reading text runs from UTF-8 files (`ReadTextOrLiteral`) so script
runs survive the argv boundary. `golden.cpp` stays reference-only (it drives the
untouched `kb_text_shape`); this executable is never linked into the shipped
`qor_textshaping` module. The ported implementation source list is held in a
CMake variable shared with the library so the two cannot drift apart.

Step D is green only when this tool's output matches the committed goldens.
Step G turns the comparison into a QORTest case.