# machinery contract

Byte-offset typed access helpers in namespace `qor::qb`, vendored from
HarfBuzz: `StructAtOffset` and `StructAtOffsetUnaligned` reinterpret a
pointer plus a byte offset as a reference to `Type`.

## Contract

- The caller guarantees the resulting address lies within a live object
  and that the offset arithmetic does not overflow.
- The aligned variant requires the offset to preserve `Type`'s
  alignment. The unaligned variant exists for walking packed buffers —
  stride-based arrays, glyph records — where alignment cannot be
  guaranteed; it suppresses the compiler's cast-alignment diagnostic.
- The diagnostic suppression is expressed with a GCC pragma and has no
  effect on other compilers, which may still warn about the cast.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`.