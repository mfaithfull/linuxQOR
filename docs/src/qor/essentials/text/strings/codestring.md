# CodeString contract

`CodeString<C>` is the string over text embedded in code: immutable
contents, fixed character type `C`, fixed encoding. It wraps
`ConstBuffer<C>`, a non-owning pointer-and-count view, so the string
never copies or frees the underlying bytes. `CodeStringA` is
`CodeString<char>`; `CodeStringW` is `CodeString<wchar_t>`.

## Ownership and lifetime

- The array-literal constructor binds to the literal's storage and
  excludes the terminating NUL from the length.
- The `(pointer, count)` constructor assumes the caller keeps the
  pointed-to text alive for the lifetime of the `CodeString`, and that
  the text does not begin with a NUL unit — a leading NUL is treated as
  empty.
- Copies and assignment share the same underlying bytes; there is no
  write path, so sharing is always safe.
- `Reset()` does nothing: embedded text cannot be cleared.
- `Clone()` produces another view over the same bytes, not a copy of
  the text.

## Encoding and access

- `GetEncoding()` reports the code page declared for `C` by
  `encoding_of<C>`: the encoding is a property of the character type,
  not of the instance, and cannot be changed per instance.
- `Length()`/`size()` count code units of `C`, not bytes.
- `At()` and `operator[]` report out-of-range access through the text
  error reporter. The reporter is continuable, so callers must bound
  indices themselves and must not rely on an exception to stop a bad
  index.
- Iterators are raw iterators over `const C`; there is no codec-based
  codepoint stepping. Character-by-character operations on multibyte
  text need a codec-aware string type instead.