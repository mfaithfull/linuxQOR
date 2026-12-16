# EncodedBuffer contract

`EncodedBuffer<T, defaultMib>` is a `MutableBuffer` whose header carries the
text's Mib encoding. It exists for strings that hold a specific code page's
text and must remember which.

## Layout

`sEncodedBufferHeader` begins with the Mib and ends with the plain
`sBufferHeader` fields (allocation size, reference count, in-use count). The
base writes its header at the end of the header region, so the two structures
overlay exactly: the encoding field sits before the base's fields and both see
the same allocation. This is why the layout comment "must end with a copy of
sBufferHeader" holds — change either side and the overlay breaks.

## Encoding

`GetEncoding` reads the header field and returns `Mib::C` when nothing is
allocated; `SetEncoding` writes it. Every constructor path stamps the
encoding: `defaultMib` for the default paths, the source's encoding for
copy, move and assignment. `HeaderOnCopy` carries the encoding across
reallocations, falling back to `defaultMib` when there is no old header.

A move **steals**: the base move constructor nulls the source's pointer, so the
source is left empty (`Length()` 0) and the destination owns the block. That is
also why the encoding has to be captured before the base move runs — after it,
there is no header left to read. The move constructor delegates to a private
two-argument form for exactly that reason, and move assignment grabs the
encoding into a local before forcing the base's move overload.

`SetEncoding` writes in place even when the block is shared, so the encoding
is effectively shared by copies — treat it as fixed per buffer instance at
construction, not something sharers may diverge on.