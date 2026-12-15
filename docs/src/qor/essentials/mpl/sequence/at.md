# at contract

`at<N, C>` yields the Nth element of the dynamic type pack, transformed by the
continuation `C`. `N` is supplied as a type carrying a static `::value` (such
as `mpl::uint_`); the fixed aliases `at0` through `at9` are conveniences for
the small indices. The eager form `eager::at<List, N>` works on a list type
rather than a loose pack.

The contract assumes the index is in range: `at` performs no bounds check, and
an index at or beyond the pack length fails to compile through the underlying
drop rather than yielding a fallback element.