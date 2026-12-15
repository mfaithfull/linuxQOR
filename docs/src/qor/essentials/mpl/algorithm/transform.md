# transform contract

`transform<F, C>` applies the continuation `F` to every element of the input
pack and passes the results to `C`, in input order. The default `F` is
`identity`; the default `C` is `listify`.

A `cfe<F>` specialization applies the wrapped template directly to each element,
without the per-element continuation indirection; when both `F` and `C` are
`cfe`-wrapped, `C` is instantiated directly on the results. Implausibly large
packs are rejected at the continuation dispatch rather than instantiated deeply.

The eager form `eager::transform<List, F>` resolves the same mapping directly
over a list type.

Assumes `F` is a unary metafunction and `C` any continuation.