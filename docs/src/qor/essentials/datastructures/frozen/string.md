# frozen string contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). `qor::frozen::basic_string` is a
non-owning, constexpr string over an external character buffer: it
stores a pointer and a length and never allocates.

- Constructed from a string literal (length minus the terminating nul),
  from a pointer and length, or — when `qor_pp_has_string_view` — from
  a `std::basic_string_view`, with an explicit conversion back to a
  string view. The referenced buffer must outlive the string; nothing
  here extends its lifetime.
- Comparison is lexicographic over the stored characters; `operator==`
  compares size then element by element.
- `elsa<basic_string>` hashes through `bits::hash_string.h`, and a
  `std::hash` specialisation is provided for the same type so frozen
  unordered containers can hash frozen strings.
- `string_literals::_s` builds frozen strings of each character width
  from literals.

The QOR change is the namespace, the guard style and the `qor_pp_*`
feature macros in place of upstream's own checks. Upstream Frozen
semantics apply otherwise.