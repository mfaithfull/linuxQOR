# definitions contract

definitions.h is the module's type vocabulary (plan Step D). It carries no bodies and needs
no `.cpp`: it declares the scalar typedefs, the enums, the macros and the struct
declarations that every other header in the aggregate depends on. The aggregate includes it
ahead of api.h and the subsystem headers, so these types are visible to everything below
it. It is the lowest layer of the type system.

Contents:

- **Scalar typedefs** — the `kbts_*` fixed-width and pointer-sized aliases
  (`kbts_u8` .. `kbts_u64`, `kbts_s8` .. `kbts_s64`, `kbts_b32`, `kbts_un`, `kbts_sn`,
  `kbts_uptr`), mapped in Step B onto `<stdint.h>` fixed-width types, `size_t`,
  `ptrdiff_t` and `bool`. The `KBTS_FOURCC` macro packs four bytes into a `kbts_u32`
  table tag. These are defined here rather than pulled from core/macros.h, which the
  aggregate includes only after this header.
- **Enums** — the flagged and enumerated values the API and engine pass around: Windows
  language ids and `kbts_language`; break flags, break-state and break-config flags, and
  the Japanese line-break style; shape-context flags; text format; direction and
  orientation; shaping table; shape error; allocator op kind; blob table id and blob
  version; load-font error; font version, style flags, weight and width; glyph flags;
  joining feature; user-id generation mode; decode-UTF-16 flags; font-info string id;
  variation axis and instance flags; Unicode joining type, flags and bidirectional class;
  line-break and word-break classes; shaper, script tag and script; and feature tags. Each
  is a `typedef` of a fixed-width type paired with an `enum` of named constants.
- **Struct declarations** — forward `typedef struct` declarations for the engine-internal
  and on-disk record types (`kbts__gdef`, `kbts__cmap_14`, `kbts__gsub_gpos`, `kbts__maxp`,
  `kbts__hea`, `kbts__head`, `kbts__langsys`, `kbts__feature`, `kbts_shaper_properties`,
  `kbts_shape_config`, `kbts_glyph`, `kbts_glyph_config`, `kbts_shape_context`,
  `kbts_glyph_storage`, `kbts_shape_scratchpad`), and the full definitions of the public
  data carriers: the allocator op and callback types, the blob table and header, the
  load-font state, the font and font-info types, feature override, variation,
  break/bracket/break-state, the decode and encode-UTF-8 results, glyph classes, glyph,
  the shape codepoint and its iterator, the glyph iterator, the arena types, glyph storage
  and glyph parent, the font-coverage test, run and run2, uid, and the variation
  axis/instance info.

Script-vocabulary move (21 Dec 2026): the script tag/script enums (`TS_script_tag` /
`TS_script_tag_enum`, `TS_script` / `TS_script_enum`), the `QOR_PP_TS_FOURCC` macro and the
`TS_ScriptTagToScript` lookup no longer live here — they moved verbatim to `qor_unicode`
(`unicode/scripts_ts.h`). definitions.h now includes that header and re-exports the
typedefs, enum types and enumerators (`using` / C++20 `using enum`) plus the function, so
every shaping call site still sees them unqualified and unchanged. The ordinal `TS_script`
and qor_unicode's UCD-faithful `script` coexist by design; consolidation is deferred
(opportunities doc §8).

Segment-vocabulary move (22 Dec 2026, qor_text_plan_3 D-1): the segment-owned vocabulary —
break flags, break-state and break-config flags, text format, the Japanese line-break
style, direction and orientation, the break/bracket/break-state structs, the
grapheme/syllabic/USE classification enums and states, and the unicode property enums —
moved verbatim to `segment/definitions.h` (qor_textsegment). definitions.h includes that
header and re-exports the types and enumerators (`using` / C++20 `using enum`), so every
shaping call site still sees them unqualified. The types are shared verbatim so both DLLs
agree on their layout — `TS_break_state` crosses the DLL boundary by value through
`TS_shape_context`, so any layout change is a bug, not a re-baseline.

Dependencies: definitions.h includes `unicode/scripts_ts.h` (its first include, which pulls
in `configuration.h` and `<stdint.h>`); it otherwise relies on the standard includes the
aggregate pulls in first and defines its own scalar typedefs. api.h, the subsystem headers
and every `.cpp` depend on it. It records the type contract, not behaviour: no function
bodies live here, and nothing in it may acquire a body without becoming a `.cpp`-backed
construct.