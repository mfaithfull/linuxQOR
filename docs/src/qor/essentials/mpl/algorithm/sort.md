# sort contract

`sort<F, C>` yields the input pack sorted under the binary comparison
predicate `F`, passed to `C`. The sort is stable: elements the comparison
considers equal keep their input order. The default `F` is `less_than<>`, giving
ascending order by `::value`; the default `C` is `listify`.

The eager form `eager::sort<List, Comp>` resolves the same sort directly over a
list type.

Assumes `F` is a strict comparison predicate over types and `C` any
continuation.