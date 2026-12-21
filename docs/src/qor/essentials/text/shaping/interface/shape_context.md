# ShapeContext contract

ShapeContext is the exported pimpl wrapper over the internal `TS_shape_context*`
handle. It provides the convenient context API that does the whole shaping job in
one place: sizing, placing and creating the context (optional allocator, fixed
memory and flags) and destroying it; pushing and popping fonts (from file or
memory, with optional variations and a returned context-font handle); `Begin`,
`End` and `Run` to drive shaping; adding input as codepoints, UTF-32 or UTF-8
(with optional user ids and user-id generation modes); feature-override push/pop;
manual-run control; codepoint iteration and lookup by index; per-context-font
variations and global variations; and `Error`.

Construction: the Create variants are constructors (`ShapeContext(Allocator,
AllocatorData)` and `ShapeContext(Allocator, AllocatorData, Flags)`); the Place
and FixedMemory variants are static factories (`Place`, `Place2`,
`PlaceFixedMemory`, `PlaceFixedMemory2`) per decision Q4, avoiding the
`ShapeContext(0,0)` overload ambiguity. The destructor calls
`TS_DestroyShapeContext`, which is safe unconditionally — it frees the arenas
and frees the context itself only when Create-allocated.

Font handling: `PushFont` and its variants return the context-font handle
(`uint32_t`), not the raw `TS_font*`, keeping the dangling-pointer case off the
happy path (risk R2). Fonts pushed via `PushFontFromFile` or `PushFontFromMemory`
are context-allocated and freed on pop or destroy; fonts pushed via `PushFont`
are caller-owned and must outlive the context or the push.

Thread safety: ShapeContext is not thread-safe — it holds a single context with
internal arenas. Only ShapeConfig is shareable across threads (immutable).

Interop: `Context()` exposes the underlying `TS_shape_context*` for code holding
the TS vocabulary.