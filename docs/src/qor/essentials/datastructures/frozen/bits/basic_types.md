# frozen bits basic_types contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). The fixed-capacity containers underlying
the frozen data structures, in `qor::frozen::bits`.

- `carray<T, N>` is a fixed-size array container: zero-initialised
  storage, `N` is part of the type, iterators are raw pointers, and
  `at` bounds-checks before indexing. Constructing from a smaller array
  or a shorter initializer list is a compile-time error. The `N = 0`
  specialisation is an empty type carrying only the typedefs.
- `cvector<T, N>` is the same fixed storage with a runtime size
  counter: `push_back` appends without a capacity check, so the caller
  must guarantee the size stays within `N`; `pop_back` and `clear` only
  move the counter. The perfect-hash bucket accumulation relies on
  checking the size before each push.
- `ignored_arg` is the dummy parameter that lets the `make_set` /
  `make_map` empty forms share one overload shape.

Bounds enforcement is the caller's responsibility wherever the API
exposes unchecked access; the containers guarantee storage of exactly
`N` elements, never more. Upstream Frozen semantics apply otherwise,
except that the QOR copy formats the `at` failure message with the
offending index and bound.