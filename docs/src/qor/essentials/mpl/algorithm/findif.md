# findif contract

`find_if<F, FC, NFC>` scans the input pack for the first element satisfying the
predicate `F`. When found, `FC` is called with the pack starting at that element
—the element itself and everything after it. When no element satisfies `F`,
`NFC` is called with an empty pack instead. `NFC` defaults to `FC`, so a single
continuation can serve both outcomes.

The eager form `eager::find_if<Cond>` resolves the same search directly over a
list type.

Assumes `F` is a continuation predicate and `FC`/`NFC` any continuations.