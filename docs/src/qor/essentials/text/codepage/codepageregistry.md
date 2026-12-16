# CodePageRegistry contract

The registry is the Mib-to-code-page map that the whole text layer resolves
encodings through. `TheCodePageRegistry()` returns the one process-wide
instance, a file-static in the translation unit; there is no per-module
registry. Registration is expected to happen during module initialisation,
before codecs are resolved.

`Register` inserts a page under a Mib and indexes its metadata; the Mib map
does not replace an existing entry (`insert` semantics). The metadata - name,
MIME name and alias list - is passed to `Register` alongside the `AnyObject`,
because the registry is type-erased and cannot recover it from the stored
object; `CodePageRegEntry` reads it from the `CodePage` it holds and passes it
through. Empty name, MIME or alias strings are not indexed. Index keys are
overwritten by a later registration, so a duplicated name, alias or MIME
resolves to the most recent registrant while the Mib map keeps the first page.

`Unregister` removes the Mib entry and prunes every index entry that points at
it, so a deregistered page leaves no dangling keys. The destructor clears the
map and all three indexes.

Lookups: `GetCodePage(Mib)` is the primary path. `GetCodePageByName`,
`GetCodePageByAlias` and `GetCodePageByMIME` resolve through the secondary
indexes (name/alias/MIME -> Mib) and return the same object the Mib lookup
returns. Every miss - unknown key, or an indexed Mib whose entry is gone -
returns `AnyObject::EmptyObject()`; `AbstractString::GetCodec` treats the empty
object as "no code page" and throws `std::logic_error`. Callers convert the
returned object to their typed codec pointer through `AnyObject`'s conversion
operator, which yields null for the empty object.

Every public operation holds one mutex across the Mib map and the three
indexes, so registration and lookup are safe against each other (review B52).
The mutex is not reentrant, and no caller code runs under it.

The registry stores non-owning pointers (inside `AnyObject`), so it neither
constructs nor destroys code pages. Code page entries must be registered and
unregistered while the registry itself is alive; because entries live as
statics in another translation unit, their destruction order relative to the
registry is not guaranteed at exit.