# CodePageRegEntry contract

`CodePageRegEntry<C, M>` is the RAII handle that puts a code page into the
registry. Construction registers the page pointer — wrapped in a `TypedAny`
of the codec interface — under M, and passes the page's name, MIME name and
alias list, read through the public `CodePage` accessors, to `Register`,
which builds the registry's secondary indexes; destruction unregisters M and
prunes the index entries pointing at it. The entry does not own the code
page: the page object must outlive the entry, which is why the text module
declares pages and entries together as function-local statics, pages first.

Registration is keyed by Mib alone, so one Mib maps to one page; the
registry's insert semantics mean a duplicate registration is ignored rather
than replacing.