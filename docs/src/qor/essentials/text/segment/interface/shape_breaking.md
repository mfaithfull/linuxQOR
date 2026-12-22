# ShapeBreaking contract

ShapeBreaking is the exported value-hold wrapper over `TS_break_state`, re-homed to
qor_textsegment (qor_text_plan_3 §4.4) and marked `qor_pp_module_interface(QOR_TEXTSEGMENT)`.
It holds `TS_break_state m_state` by value; there is no pimpl — a heap indirection would
buy nothing. The name is kept from its shaping home because the whole carve is
name-preserving; its only consumers are tests and docs.

Construction: zero-initialises `m_state` with `std::memset`. The caller then calls `Begin`
to initialise the break state via `TS_BreakBegin`. Move operations copy the struct and
zero the source.

Methods: `Begin(ParagraphDirection, JapaneseLineBreakStyle, ConfigFlags)` calls
`TS_BreakBegin`; `AddCodepoint(Codepoint, PositionIncrement, EndOfText)` calls
`TS_BreakAddCodepoint`; `End()` calls `TS_BreakEnd`; `Break(Break)` calls `TS_Break` and
returns `int`.

One-shot statics: `BreakEntireString`, `BreakEntireStringUtf32`, `BreakEntireStringUtf8`
for breaking an entire string in one call; `GuessTextProperties`, `GuessTextPropertiesUtf32`,
`GuessTextPropertiesUtf8` for a quick mono-script, mono-direction guess that stops at the
first glyph with a strong script/direction associated to it.

Contract: inside the module its calls to `TS_Break*`/`TS_Guess*` are local (no import) —
the definitions live in this module's break_entry.cpp, break_engine.cpp and
text_properties.cpp. `TS_break_state` is held by value and crosses the DLL boundary by
value through shaping's `TS_shape_context`, so both DLLs must agree on its layout, which
the shared segment/definitions.h guarantees. Thread safety: not documented as shareable;
per-instance mutable state.