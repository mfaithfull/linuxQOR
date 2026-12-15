# call contract

`call<C, Ts...>` invokes the continuation `C` on the type pack `Ts`, dispatching
to `C::f<Ts...>`. It is the fundamental invocation primitive: every eager form
in the mpl library is expressed through it, so a continuation that works under
`call` works under the eager helpers.

`unpack<C>` adapts a list type for `call`: it extracts the list's elements into
a pack and applies `C` to them, so `call<unpack<C>, List>` is equivalent to
`C` applied directly to the list's elements. `call_f` wraps a call as a
continuation for use inside another metafunction chain, guarding against
implausibly large packs by rejecting them rather than instantiating deeply.

The contract assumes `C` is a metafunction class with a nested template `f`;
anything else fails to compile at the point of call.