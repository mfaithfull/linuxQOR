# drop contract

`drop<N, C>` discards the first `N` types of the dynamic pack and applies the
continuation `C` (default `listify`) to the remainder. `N` is a type carrying a
static `::value` (such as `mpl::uint_`). Large drop counts are consumed in
chunked steps so that instantiation depth stays bounded regardless of `N`.

Composition shortcuts exist for the common `front<C>` and `identity`
continuations at the smallest indices, avoiding the general dispatch.

The contract assumes `N` does not exceed the pack length: `drop` performs no
bounds check, and an out-of-range `N` fails to compile rather than yielding an
empty or partial result. The eager form `eager::drop<List, Index>` works on a
list type.