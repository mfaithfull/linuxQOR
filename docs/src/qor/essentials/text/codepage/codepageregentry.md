# CodePageRegEntry contract

`CodePageRegEntry<C, M>` is the RAII handle that puts a code page into the
registry. Construction registers the page pointer — wrapped in a `TypedAny`
of the codec interface — under M; destruction unregisters M. The entry does
not own the code page: the page object must outlive the entry, which is why
the text module declares pages and entries together as function-local
statics, pages first.

Registration is keyed by Mib alone, so one Mib maps to one page; the
registry's insert semantics mean a duplicate registration is ignored rather
than replacing.