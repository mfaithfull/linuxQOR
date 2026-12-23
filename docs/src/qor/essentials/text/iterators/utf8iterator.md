# UTF8Iterator contract

`AdvanceUTF8ly` plus the `UTF8Iterator`/`UTF8ConstIterator`/`UTF8Reverse`/
`UTF8ConstReverse` families turn any container of char-like units into
code-point-stepping iterators. They are what `UTF8String` uses, and they are
what lets `AbstractString` count characters rather than bytes.

## Stepping

Forward: a byte at or below 0x7F is one step; otherwise the lead-byte table
gives the sequence length and the iterator advances that many units, clamped
to end. A lead byte whose table value is 0 or above 6 (malformed) is skipped
without counting as a step, so malformed bytes are transparently passed over.
The table is the authority on length; continuation bytes are not verified, so
a lead byte followed by junk still counts as one step of the declared length.

Backward: continuation bytes (0x80-0xBF) are skipped; lead bytes and ASCII
count as one step. This assumes well-formed or table-consistent sequences —
stepping backward lands on a lead byte.

Forward movement clamps to end and backward movement clamps to begin, so an
iterator can be advanced past either boundary without reading out of range.

## Distance

`distance` returns the pointer (byte) distance between iterators, not a
code-point count — deliberately, as the source notes: pointer distance and
code-point distance reach zero together, and counting characters would cost
more. Consumers use subtraction for storage sizing (the UTF8String
iterator-range constructor uses it as a unit count), never as a character
count.

Subtraction is therefore **never** a character count and **never** a grapheme
count; `D165` relies on this (the `operator[]` storage-sizing fix delegates to
`AdvanceUTF8ly::distance`, which returns units). This is a documented gotcha, not
a defect to "fix first": the qor_text_opportunities A5 row's "fix iterator
distance first" phrasing is a mischaracterisation of this deliberate behaviour.
Grapheme-aware iteration is delivered through `AbstractString::Graphemes()`
(qor_text_plan_8b A5), which works on decoded code points via the
`qor::GraphemeBreakPositions` driver and never touches these iterators.

## Container requirements

The container must expose begin/cbegin/rbegin/crbegin and their end
counterparts through the matching begin/end functor; the iterator families
inherit the underlying `Iterator` constructors.