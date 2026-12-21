# CodePageBase and the codec contract

This header holds two things the whole code page family depends on: the Mib
enumeration and the `AbstractCharacterCodec` interface.

## Mib

Mib values are external character-set identifiers, not an internal sequence:
C is 0, ASCII is 3, UTF-8 is 106, and the Unicode family sits at 1000, 1015
and 1017. The intervening ISO enumerators follow the ISO 10646 naming order.
Because the values are identifiers shared with the outside world and used as
registry keys, they must not be renumbered; new enumerators may only append.

## AbstractCharacterCodec<C>

The codec interface every code page implements. `Encode` writes the encoded
form of a `CodePoint` into `space`, advancing `space` and decrementing
`available` by the units written, returning false when there is no space.
`Decode` consumes exactly one code point from `chars`, advancing `chars` and
decrementing `available`, returning the page's replacement value for
malformed input. Neither may throw for malformed input; substitution is the
policy.

The string layer depends on "one code point per `Decode` call": its counting
loops decrement their remaining count by one per call and step their iterator
by one code point, so a codec that consumed a different number of calls'
worth of input would miscount. Implementations must keep `available` and
`chars` consistent enough for callers that recompute the remainder from their
own iterators.

`CodePageBase<C, M>` adds the static `GetMib()` and deletes copies; it
re-declares the pure virtuals for the page's own character type.