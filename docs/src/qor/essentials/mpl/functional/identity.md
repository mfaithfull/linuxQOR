# identity contract

`identity` is the identity metafunction: applied to any type it yields that
type unchanged. It is the default continuation throughout the mpl library, so
a chain of continuations that reaches `identity` terminates there — it has no
continuation of its own. It also serves as a placeholder where an algorithm
needs a "no change" step, such as an unneeded predicate or an untransformed
argument in `each`.

The eager form is a plain type alias that yields its argument. The contract
assumes nothing of the input type: `identity` imposes no requirements and
never fails to compile on any well-formed type.