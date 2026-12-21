# ShapeFont contract

ShapeFont is the exported value-hold wrapper over `TS_font` (not pimpl — `TS_font`
is a value type returned by value with caller-visible memory semantics). It holds
`TS_font m_font` by value and provides the font loading, validity and
information/metric/name-string queries.

Construction: the static `FromFile` and `FromMemory` factories pass `FileData = 0`,
so the file image is freed internally and the caller's bytes are never retained
(verified in `font/lifecycle.cpp`: `TS_PlaceBlob` copies into `OutputMemory` and
sets `Font->Error = Result`). The destructor calls `TS_FreeFont`, which is safe
unconditionally — it frees only `Font->Blob` and is a no-op when there is no
blob/allocator. The move operations zero the source's `Blob` so a moved-from
font's destructor is a no-op. The factories do not throw — load failure is
reported by `IsValid()`, mirroring `TS_FontIsValid`.

Methods: `IsValid`, the info/variation/metric/name-string queries are methods;
`Count` and `WindowsIdsForLanguage` are statics.

Thread safety: ShapeFont is safe for concurrent read-only use after load only
when it is not pushed into a context — context shaping mutates the font
(`TS_ShapeBegin` clears the font's Interned flags; `TS_ShapePushFont2` binds the
caller's font into the context, `engine/context_font.cpp` Ln 205-227).

Interop: `Font()` exposes the underlying `TS_font*` for code holding the TS
vocabulary.