# UTF16Iterator contract

`AdvanceUTF16ly` plus the `UTF16Iterator`/`UTF16ConstIterator`/`UTF16Reverse`/
`UTF16ConstReverse` families turn any container of char16_t-like units into
code-point-stepping iterators, mirroring the UTF-8 iterator design.

## Stepping

Forward: a unit outside the surrogate range (below 0xD800 or above 0xDFFF)
is one step; any unit inside the surrogate range is stepped over as two units
— one code point — without distinguishing high from low. Backward: units
inside the surrogate range are skipped; everything else counts as one step.
Forward movement clamps to end and backward to begin, though the surrogate
step itself is not clamped per step against the remaining distance, so a
trailing unpaired surrogate can leave the iterator past end.

## Distance

`distance` returns the pointer (unit) distance between iterators, not a
code-point count — deliberately, as the source notes. Consumers use
subtraction for storage sizing, never as a character count.

## Container requirements

The container must expose begin/cbegin/rbegin/crbegin and their end
counterparts through the matching begin/end functor; the iterator families
inherit the underlying `Iterator` constructors.