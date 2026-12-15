# mpl contract

`mpl.h` is the umbrella header for the whole meta-programming library: including
it brings the full `qor::mpl` namespace into scope — the algorithm,
compatability, functional, functions and sequence headers, the root headers, and
`essentials/traits/typetraits.h`, so type predicates such as `is_same` come
along.

It guarantees nothing beyond inclusion: no additional definitions, and no
ordering constraints for callers beyond what each included header provides.
Consumers that need only part of the library should include the specific headers
instead.