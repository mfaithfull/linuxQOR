# fork contract

`fork<F0, F1, ..., C>` runs several continuations, passing the entire dynamic
type pack to each of them, and hands all of their results to the trailing
continuation `C`. `fork_front<F, C>` applies `F` to the pack and passes `F`'s
result prepended to the original pack to `C`.

`each` is meant to run continuations positionally, pairing each continuation
with the dynamic parameter at its position and handing the results to a
trailing continuation. Note a divergence in the current implementation: the
two-continuation form pairs positionally, but the general form applies every
continuation to the whole pack. Callers should not rely on positional pairing
for more than two continuations.

All forms assume the continuations are metafunction classes and guard against
implausibly large packs at the continuation dispatch.