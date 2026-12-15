# take contract

`take<N, C>` (default `listify`) keeps the first `N` types of the dynamic pack,
in their original order, and applies `C` to the result. `N` is a type carrying
a static `::value` (such as `mpl::uint_`). The eager form `eager::take<List, N>`
works on a list type.

The contract assumes `N` does not exceed the pack length: taking more elements
than exist fails to compile through the underlying drop rather than yielding a
truncated or padded result. Taking `0` elements yields an empty sequence, and
taking the whole pack yields the pack unchanged.