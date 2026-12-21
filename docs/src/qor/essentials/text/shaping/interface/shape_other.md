# ShapeOther contract

ShapeOther is the exported static-utilities wrapper. It provides the codecs
(`DecodeUtf8`, `DecodeUtf16`, `EncodeUtf8`), script helpers (`ScriptDirection`,
`ScriptIsComplex`, `ScriptTagToScript`), and the font-coverage test
(`CoverageTestBegin`, `CoverageTestCodepoint`, `CoverageTestEnd`).

All methods are static — the class has no instance state. The font-coverage test
follows decision Q3's recommendation of static helpers over the TS structs
(minimal): the caller manages the `TS_font_coverage_test` struct directly.

Thread safety: all methods are stateless or operate on caller-provided buffers,
so they are safe for concurrent use.