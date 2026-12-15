# foldleft contract

`fold_left<F, C>` folds the input pack left over a binary function `F`: the
first element of the pack is the initial state, and each following element is
combined as `F(state, element)`, left to right. The final state is passed to `C`.
A `cfe<F>` specialization accepts a template template parameter directly.

Because the first element is the state, the pack must be non-empty; use
`push_front` to prepend state when needed. The eager form
`eager::fold_left<List, State, Func>` prepends `State` and folds, so it is the
form to use when the state is supplied separately.

Assumes `F` is a binary function over types and `C` any continuation.