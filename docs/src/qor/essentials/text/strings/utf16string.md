# UTF16String contract

`UTF16String` is an owning, mutable UTF-16 string with codepoint-aware
iteration; `WindowsString` is its alias. It wraps `MutableBuffer16`
and steps characters through the UTF-16 codec rather than raw code
units.

## Length and access

- `Length()`/`size()` return a cached count of codepoints, not code
  units. The cache is maintained on construction, assignment and
  `Reset`, and recomputed by walking the iterators.
- `IsEmpty()` reflects the buffer's code-unit count, not the codepoint
  cache.
- `At(index)` returns the code unit at a code-unit index,
  bounds-checked by the buffer.
- `operator[](index)` indexes by codepoint: it walks the iterators to
  the index and returns the decoded codepoint as `char32_t`, throwing
  `std::out_of_range` past the end. `At` and `operator[]` therefore
  index in different units — code units versus codepoints — and the
  two must not be used interchangeably.
- Codec-based operations require a code page registered for UTF-16;
  the registry is populated by the text module's `ThisModule`, and
  `GetCodec` throws `std::logic_error` when none is registered.

## Construction and ownership

- The array-literal constructor excludes the terminating NUL.
- `std::u16string` constructs by unit copy through the buffer, and where
  `wchar_t` is 2 units `std::wstring` does too (enable_if-guarded, the A12
  precedent); the copy goes through `MutableBuffer::Write`, so an embedded NUL
  survives where the `(pointer, count)` constructors would reject a leading one.
- The `(pointer, count)` constructor assumes the caller supplies valid
  UTF-16 and that the first unit is not NUL; a leading NUL is treated
  as empty (buffer rule).
- Where `wchar_t` is 2 units, `UTF16String` also takes `const wchar_t*` +
  count and `const wchar_t(&)[N]`, copying units per element; `WindowsString`
  can then be built from wide literals. Where `wchar_t` is not 2 units those
  constructors do not exist — wide literals there are UCS4 territory, which
  `UCS4String` covers.
- Copies share copy-on-write; moves steal the buffer.
- `GetEncoding()` is fixed to UTF-16 for the type.

## Usage caveat

- The custom iterators assume variable-width encoding, so `UTF16String`
  should not be passed directly to std ranges and algorithms that
  assume fixed-width characters; use the iterators the class exposes
  instead.