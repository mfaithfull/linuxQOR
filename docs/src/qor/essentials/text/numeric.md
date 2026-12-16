# Numeric formatting contract

`numeric.h` is a header-only free-function surface that turns a numeric value
into a qor string of **any** string type. It is the formatting half of the
numeric conversion pair; the parsing half lives on the string classes as
`ToInteger`/`ToDouble` (see `abstractstring.md`).

## Shape

Three templates over the caller's string type, so one definition serves every
string class through its own codec and no per-type boilerplate is needed:

- `FormatAscii<StringT>(const char* first, size_t count)` — the shared encoder.
- `FormatInteger<StringT>(long long value)`
- `FormatDouble<StringT>(double value)`

The string type cannot be deduced from a numeric argument, so it is always
explicit: `FormatInteger<UTF8String>(42)`.

The integer and double entry points are **separately named** rather than
overloaded on one `ToText`. An overloaded pair taking `long long` and `double`
is ambiguous for an `int` literal, since integral promotion and floating
conversion are the same rank; distinct names remove that trap entirely.

## Encoding path

`std::to_chars` renders the value into a fixed `char` buffer — 32 bytes for an
integer, 64 for a double — and a non-success `std::errc` throws
`std::logic_error`. The rendered ASCII is then fed through the string's own
codec: a default-constructed probe string supplies `GetCodec()`, each character
is wrapped in a `CodePoint` and encoded into a scratch space of at most four
units, and the units are appended to a fresh `BufferT`. The result is built
from that buffer, so the output carries the target type's encoding rather than
raw bytes.

Because the rendered text is ASCII, every character encodes to a single unit in
UTF-8, UTF-16, UTF-32 and the Latin-1 code pages, so the round trip is exact
and the character count equals the rendered length.

## Locale

ASCII digits and `.` as the decimal point only, and `-`/`+` for the sign. No
locale is consulted and no locale facet is required, so the behaviour is the
same for every string type and every platform. Locale-aware formatting is out
of scope: no locale data is plumbed into this layer.

## Scope

No arbitrary precision, no hexadecimal output, and no precision or width
control — `std::to_chars` emits the shortest round-tripping form, which for a
double may be scientific notation at extreme magnitudes. Callers that need a
fixed layout format elsewhere.

## Parsing

Formatting is the inverse of the string classes' `ToInteger`/`ToDouble`, which
decode code points, accept an optional sign and ASCII digits, and throw
`std::invalid_argument` on malformed input. The two halves are deliberately not
linked by a shared implementation: parsing walks decoded code points through
the codec, while formatting renders ASCII and encodes it back through the
codec.