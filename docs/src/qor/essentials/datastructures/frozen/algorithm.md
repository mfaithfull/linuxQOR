# frozen algorithm contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). Provides compile-time string searchers and
a `search` fallback, in namespace `qor::frozen`.

- `knuth_morris_pratt_searcher` and `boyer_moore_searcher` are built
  from a string literal via `make_knuth_morris_pratt_searcher` /
  `make_boyer_moore_searcher`; the searcher size is the literal length
  minus the terminating nul, and the tables are built constexpr.
- Each searcher's call operator returns a pair of iterators delimiting
  the match, or the end iterator pair when there is no match. The KMP
  searcher works over forward iterators; the Boyer-Moore-Horspool
  searcher requires random-access iterators.
- `search(first, last, searcher)` is the pre-C++17 `std::search`
  spelling in terms of a searcher callable.

Semantics are the upstream Frozen semantics; the QOR change is the
namespace and guard renaming only.