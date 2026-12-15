# MutableBuffer contract

`MutableBuffer<T, LayoutT>` is the copy-on-write, reference-counted buffer
that backs every string in the text module. It is deliberately the low-level
allocator of the library: the memory itself is raw new/delete over a single
block, because the block carries its own header and footer and the buffer
must hand out raw pointers to system APIs. The rest of the library avoids raw
ownership primitives; this type is the exception by design.

## Layout

One allocation holds, in order: the header (`sBufferHeader` — allocation
size, reference count, in-use unit count), the units, and the footer
(`sBufferFooter` — reference count). `LayoutT` parameterises the header and
footer sizes, which is how `EncodedBuffer` extends the header without the
base knowing. Header and footer are located from the allocation size, and the
in-use length lives in the header.

Allocation sizes are padded by OR-ing a rounding bit into the byte count,
which only ever grows the allocation — it is not a true alignment rounding —
and debug builds zero the block on allocation.

## Copy-on-write

Copies share the block and increment the reference count, so copying is
essentially free. Every mutating operation (`Set`, `Write`, `Insert`,
`Remove`, `Reset`, growth from `Reserve`) first reallocates a private copy
when the reference count is above one. `Write` appends at the in-use length;
it does not NUL-terminate.

## Termination and raw handles

`PrepareToModify` — called when a `Data` handle is created — makes the buffer
private and appends a NUL unit as part of the in-use length, so a buffer
handed to an external API is unshared and NUL-terminated. Buffers built from
strings or literals are not NUL-terminated inside their length; only buffers
released through a `Data` handle are. Callers must not assume one termination
rule across all construction paths.

`Data` is the smart handle for raw API use: it takes a reference on
construction and, on destruction, either validates a written length (sets the
in-use count, then releases) or simply releases. Its `operator[]`
bounds-checks against capacity, not length, because raw writes may
legitimately exceed the in-use count; an out-of-range access is reported
through `OutOfRangeError` and then reads anyway.

## Validation and overrun detection

`Validate(unitCount)` sets the in-use length when it fits within capacity
(clamping otherwise) and releases the handle's reference; the no-argument
form does not set the length. `Release` decrements the footer count and frees
at zero; `Free` reports `BufferFreeWhileSharedError` if the footer still shows
sharers, then deletes regardless. Before releasing, `BufferOverrunCheck`
compares the header and footer counts and reports `BufferOverrunError` when a
write has corrupted them — detection is best-effort and after the fact.

`At` and `operator[]` report out-of-range access through `OutOfRangeError`
and return a zero unit; they do not throw.

The .cpp provides the two serious error reporters (free-while-shared,
overrun) through the reporting proxy; both report and return.