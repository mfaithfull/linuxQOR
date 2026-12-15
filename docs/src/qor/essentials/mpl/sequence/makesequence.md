# makesequence contract

`make_int_sequence<C>` (default `listify`) generates the sequence
`uint_<0>`, `uint_<1>`, ..., `uint_<N-1>` under `C`, where `N` is a type
carrying a static `::value` (such as `mpl::uint_`). The range is half-open:
`N` is the length of the result, and the largest element is `N-1`. The eager
form `eager::make_int_sequence<N>` applies the default `listify` continuation.

The sequence is built by repeated doubling rather than one element at a time,
so instantiation depth stays shallow even for large `N`. The contract assumes
`N` is non-negative; the generation is constexpr-driven and terminates for any
`N`.