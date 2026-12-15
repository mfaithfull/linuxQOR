# stablesort contract

`stable_sort<F, C>` yields the input pack sorted under the binary comparison
predicate `F`, passed to `C`. The sort is stable: because the comparison is
strict, elements it considers equal are never displaced ahead of earlier ones,
so equal elements keep their input order. The default `F` is `less_than<>`,
giving ascending order by `::value`; the default `C` is `listify`.

The eager form `eager::stable_sort<List, Comp>` resolves the same sort directly
over a list type; the lazy form wraps it.

Assumes `F` is a strict comparison predicate over types and `C` any
continuation.