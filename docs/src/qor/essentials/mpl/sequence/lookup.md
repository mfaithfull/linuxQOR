# lookup contract

`eager::lookup<L, N>` yields the Nth element of the list type `L`, which is
first unpacked into a type pack. `build_indexed<C>` arranges a pack into an
indexed structure under the continuation `C`, grouping elements so that an
index can be resolved level by level.

The contract assumes `N` is within the range the index structure can express:
the index is decomposed into fixed-width digit groups, and a group value beyond
the available specialisations fails to compile rather than yielding a wrong
element. Indices beyond the largest supported group count are therefore
rejected at compile time. `L` must be a type that unpacks to a type pack.