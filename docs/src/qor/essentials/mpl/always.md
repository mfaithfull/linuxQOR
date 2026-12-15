# always contract

`always<T, C>` is a continuation that ignores every dynamic input and yields
`C::f<T>`; with the default continuation `identity` it simply yields `T`. It
exists to feed a fixed type into a result slot of an algorithm — for example the
yes/no arms of all, any and none, where the chosen arm must be a constant
regardless of the input pack.

`eager::always_false` is a convenience trait whose `value` is always false.

The contract assumes `C` is a metafunction class with a nested template `f`.