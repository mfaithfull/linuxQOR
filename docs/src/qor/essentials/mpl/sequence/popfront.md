# popfront contract

This TU provides two distinct constructs that share a name.

The lazy form `mpl::pop_front<C>` discards the first type of a pack and applies
the continuation `C` (default `listify`) to the remainder. It assumes the pack
is non-empty.

The eager form `eager::pop_front<List>` splits a list into a pair of members:
`::front` and `::rest`. A non-empty `mpl::list<T, Ts...>` yields `T` and
`mpl::list<Ts...>`. An empty list yields `nothing` as the front and an empty
list as the rest. Any non-list type is treated as a single element, yielding
that type as the front and `nothing` as the rest. The two forms are unrelated
mechanisms; the eager form is a struct with members, not a metafunction
invoked with `::f`.