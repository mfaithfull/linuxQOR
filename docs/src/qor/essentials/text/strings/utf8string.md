# UTF8String contract

`UTF8String` is the qor string type (`qor::String`): an owning,
mutable, UTF-8 string with codepoint-aware iteration. It wraps
`MutableBuffer<char8_t>` and steps characters through the UTF-8 codec
rather than raw bytes.

## Length and access

- `Length()`/`size()` return a cached count of codepoints, not bytes.
  The cache is maintained on construction, assignment and `Reset`, and
  recomputed by walking the iterators.
- `IsEmpty()` reflects the buffer's code-unit count, not the
  codepoint cache.
- `At(index)` returns the code unit at a code-unit index,
  bounds-checked by the buffer.
- `operator[](index)` indexes by codepoint: it walks the iterators to
  the index and returns the decoded codepoint as `char32_t`, throwing
  `std::out_of_range` past the end. `At` and `operator[]` therefore
  index in different units — code units versus codepoints — and the
  two must not be used interchangeably.
- Codec-based operations (`Transcode`, codepoint `Fill`, `operator[]`
  decoding) require a code page registered for UTF-8; the registry is
  populated by the text module's `ThisModule`, and `GetCodec` throws
  `std::logic_error` when none is registered.

## Construction and ownership

- `char` and `char8_t` array literals exclude the terminating NUL.
- `std::string` and `std::u8string` construct by unit copy through the buffer
  (char and char8_t are the same width, so it is a reinterpret per element, not
  a codec round trip); the copy goes through `MutableBuffer::Write`, so an
  embedded NUL survives where the `(pointer, count)` constructors would reject
  a leading one.
- The `(pointer, count)` constructors assume the caller supplies valid
  UTF-8 and that the first unit is not NUL; a leading NUL is treated as
  empty (buffer rule).
- Copies share copy-on-write; moves steal the buffer.
- `GetEncoding()` is fixed to UTF-8 for the type.