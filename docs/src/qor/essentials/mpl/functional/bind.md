# bind contract

`cfl` and `cfe` wrap a template template parameter so it can be used as a
continuation-capable meta closure over a dynamic type pack.

`cfl<F, C>` is the lazy form: it applies `F` to the dynamic parameters, takes
the resulting type's nested `::type`, and passes that to the continuation `C`.
It therefore requires `F<Ts...>` to have a nested `::type` — a lazy metafunction.

`cfe<F, C>` is the eager form: it applies `F` to the dynamic parameters and
passes the result directly to `C`, with no `::type` requirement. Passing an
ordinary template such as `std::tuple` or `std::pair` as `F` is valid: the
"metafunction" is simply the template instantiation itself.

With the default continuation (`identity`), both reduce to applying `F` to the
pack (`cfl` additionally extracting `::type`). Both forms guard against
implausibly large packs at the continuation dispatch rather than instantiating
deeply.