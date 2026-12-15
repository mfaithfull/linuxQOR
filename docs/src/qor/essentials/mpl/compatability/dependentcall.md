# dependentcall contract

`dcall<C, size>` is the size-guarded continuation dispatch used throughout the
mpl library. When the pack size is below an internal cap, it resolves to `C`
itself, so `C::f<Ts...>` is available; at or above the cap it resolves to an
incomplete type, turning runaway instantiation into a compile error instead of
deep or unbounded recursion. The cap exists because several mpl algorithms
recursively rebuild type packs, and an unbounded pack would otherwise exhaust
the compiler.

`dcallf<B>` selects between two ways of applying a template template parameter
to a pack: the true branch applies it to the full pack, the false branch to an
empty pack. It lets callers neutralise a pack whose size crosses a threshold
without a second dispatch layer.

The contract is purely about dispatch: `dcall` imposes no requirement on `C`
beyond being a metafunction class, and the guards are compile-time only.