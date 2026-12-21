# ShapeBreaking contract

ShapeBreaking is the exported value-hold wrapper over `TS_break_state`. It holds
`TS_break_state m_state` by value (zero-init on construction; `TS_BreakBegin`
initialises it). No pimpl: `TS_break_state` is a plain ~600-byte struct
(`definitions.h` Ln 2527-2582); a heap indirection would buy nothing.

Construction: zero-initializes `m_state` with `std::memset`. The caller then calls
`Begin` to initialise the break state via `TS_BreakBegin`. Move operations copy
the struct and zero the source.

Methods: `Begin(ParagraphDirection, JapaneseLineBreakStyle, ConfigFlags)` calls
`TS_BreakBegin`; `AddCodepoint(Codepoint, PositionIncrement, EndOfText)` calls
`TS_BreakAddCodepoint`; `End()` calls `TS_BreakEnd`; `Break(Break)` calls
`TS_Break` and returns `int`.

One-shot statics: `BreakEntireString`, `BreakEntireStringUtf32`,
`BreakEntireStringUtf8` for breaking an entire string in one call;
`GuessTextProperties`, `GuessTextPropertiesUtf32`, `GuessTextPropertiesUtf8` for
a quick mono-script, mono-direction guess that stops at the first glyph with a
strong script/direction associated to it.

Thread safety: not documented as shareable; per-instance mutable state.