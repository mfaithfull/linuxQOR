# foldright contract

`fold_right<F, C>` folds the input pack right over a binary function `F`: the
first element of the pack is the initial state, and the remaining elements are
combined from the last toward the first, each as `F(state, element)`. The final
state is passed to `C`. A `cfe<F>` specialization accepts a template template
parameter directly.

Because the first element is the state, the pack must be non-empty; use
`push_front` to prepend state when needed. The eager form
`eager::fold_right<List, State, Func>` prepends `State` and folds, so it is the
form to use when the state is supplied separately.

For commutative functions the result matches an ordinary fold; for
non-commutative ones the right-to-left application order is observable.

Assumes `F` is a binary function over types and `C` any continuation.