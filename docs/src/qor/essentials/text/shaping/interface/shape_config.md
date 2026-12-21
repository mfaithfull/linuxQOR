# ShapeConfig contract

ShapeConfig is the exported pimpl wrapper over the internal `TS_shape_config*`
handle. It represents the immutable, shareable pre-computed shaping setup:
sizing, placing and creating it (optional variation vector, allocator and UID),
the compress/deduplicate-for-cache pair, reading its UID, and destroying it.

Construction: four constructors mirror `TS_CreateShapeConfig`/`2` and
`TS_PlaceShapeConfig`/`2` (distinct arities, so no overload ambiguity; UID is an
out parameter on the variation variants). The SizeOf pair are statics. `Uid` and
the compress pair are methods (`Compress` returns the caller-memory compressed
config, 0 on failure). The destructor calls `TS_DestroyShapeConfig`, which is a
no-op on Place configs (Allocator == 0), so the destructor is safe for both
flavours.

Thread safety: ShapeConfig is the one class documented as shareable across
threads — it is immutable and trivially shared among threads
(`qor_textshaping.h` Ln 136-138).

Interop: `Config()` exposes the underlying `TS_shape_config*` for code holding
the TS vocabulary.