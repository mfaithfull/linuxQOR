# AbstractString contract

`AbstractString<ImplT, BufferT, ...>` is the CRTP base through which every
string class in qor_text implements its operations once, in terms of
iterators. Derived classes supply the storage (`BufferT`) and the iterator
families; concatenation, slicing, trimming, transcoding and filling are all
implemented here over those two.

## What derived classes must supply

The pure-virtual surface — `Length`, `IsEmpty`, `Reset`, `view`, `At`,
`Clone`, `CloneBuffer`, `ToStdString`, `GetEncoding`, `size` and the eight
begin/end iterators — is the contract every string class implements. `Length`
is a code-point count, not a storage-unit count: slicing operations count
characters, so `Left`, `Right`, `Mid` and `Erase` take and return character
counts even when the buffer holds multi-unit code points.

Optional hooks: `UpdateLength`, the `GetCodecCache`/`SetCodecCache` pair for
codec memoisation, and `GetModifiableBufferObject`, which `Fill` uses. A
string with no modifiable buffer silently ignores `Fill`.

## Codecs and counting

`GetCodec` resolves the code page for `GetEncoding` through the code page
registry and throws `std::logic_error` when none is registered; the result is
cached through the derived class's cache hooks. Every text operation
round-trips through the codec: decode one code point, encode it into the
output. The counting loops rely on two coupled conventions: the iterator
family steps one code point per increment, and the codec decrements its
`available` count by one per `Decode` call. `WriteUpToCount` therefore
consumes requested characters one per iteration. `Transcode` always converts
the whole string; its count parameter is vestigial.

## Operations

- `operator+` concatenates by copying both sides through the codec round-trip
  into a fresh buffer.
- `Left`/`Right`/`Mid`/`Erase` count characters; a count beyond `Length`
  clamps to the whole string or to empty.
- `Trim`/`TrimLeft`/`TrimRight` skip blanks using `std::locale("")`. The
  blank scan is bounded: `OffsetIterator` takes an end-stop iterator —
  callers pass the container's `cend()` for forward scans and `crend()` for
  reverse scans — and stops when the iterator reaches it, so an all-blank
  string halts at the boundary instead of running off the buffer. The
  emptiness test compares the raw forward and reverse pointer positions.
- `Fill` replaces the whole content — either one unit repeated, or a
  `CodePoint` encoded repeatedly into scratch space sized
  `kMaxCodeUnitsPerCodePoint`.
- `operator==` compares views, i.e. storage units: equality across different
  encodings compares bytes, not characters.
- `Transcode` decodes with the source codec and encodes with the target
  codec; an empty string yields an empty target.

## Assumptions

The buffer must expose `iterator`, `View` and `value_type`; the iterator
family must step by code point; the codec must consume exactly one code
point per `Decode` call. `std_string_char_for` maps a string's unit type to
the `std::basic_string` character type used by `ToStdString` (`char8_t` maps
to `char`). The codec cache holds a pointer into the registry's code page, so
the registry must outlive the string's use of it.