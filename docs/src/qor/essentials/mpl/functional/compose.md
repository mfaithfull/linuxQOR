# compose contract

`eager::compose<F, Fs...>` composes template template parameters. The result is
itself a template template parameter that, given a type pack, applies the
arguments left to right: the first argument's result feeds the second, and so
on, so `compose<A, B, C>` behaves like a template equivalent to
`C<B<A<Ts...>>>`.

The result is a metafunction class (a type with a nested template `f`), usable
wherever a continuation is expected. The contract assumes each argument is a
variadic template template parameter; the composition is purely at the type
level and imposes no further requirements on the arguments.