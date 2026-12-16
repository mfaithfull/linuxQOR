# CodePage contract

`CodePage<C, M>` is the named, abstract code page: it carries the page's
name, MIME name and alias list, and leaves `Encode`/`Decode` to the concrete
page. The default constructor is deleted — an instance must be named — and
copies are deleted.

The metadata is readable through the public accessors `GetName()`,
`GetMIMEName()` and `GetAliases()`; that is the path the registry uses to
index code pages at registration time.

`charset_of<M>` is the trait from a Mib to its code page type; the generic
form yields `CodePage<char, M>`, and every concrete code page header
specialises it for its own Mib. Consumers use it to reach the right page type
for an encoding.

The alias list is built from a caller-owned array; the order in which aliases
are stored is not part of the contract.