# list contract

`list<Ts...>` is the library's canonical sequence type: an empty struct whose
template parameters are the element types. It carries no runtime data; a list is
purely a type-level collection, and every sequence algorithm consumes and
produces it.

`listify` (`cfe<list>`) is the standard continuation that builds a list from a
type pack. `sequencify<S<Ts...>>` maps a sequence type back to its template
template parameter as `cfe<S>`, recovering how to build the sequence.

`detail::rlist` and `detail::rlist_tail_of8` are internal recursive-list
building blocks used by the reverse, sort and combinations algorithms; they are
not part of the public interface.