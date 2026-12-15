# CodePageRegistry contract

The registry is the Mib-to-code-page map that the whole text layer resolves
encodings through. `TheCodePageRegistry()` returns the one process-wide
instance, a file-static in the translation unit; there is no per-module
registry and no declared thread-safety — registration is expected to happen
during module initialisation, before codecs are resolved.

`Register` inserts a page under a Mib; an existing entry is not replaced.
`Unregister` removes the entry. `GetCodePage` returns the stored object or an
empty object when the Mib is unknown; `AbstractString::GetCodec` treats the
empty object as "no code page" and throws `std::logic_error`.

The registry stores non-owning pointers (inside `AnyObject`), so it neither
constructs nor destroys code pages. Code page entries must be registered and
unregistered while the registry itself is alive; because entries live as
statics in another translation unit, their destruction order relative to the
registry is not guaranteed at exit.