# erase contract

`erase<Index, C>` removes the element at position `Index` from the dynamic type
pack and applies the continuation `C` (default `listify`) to the remaining
types, in their original order. `Index` is a type carrying a static `::value`
(such as `mpl::uint_`). The eager form `eager::erase<List, Index>` works on a
list type.

The contract assumes `Index` is a valid position in a non-empty pack: no bounds
check is performed, so an out-of-range index wraps through the underlying
rotation and silently yields a wrong sequence rather than failing to compile.
Erasing from an empty pack fails to compile.