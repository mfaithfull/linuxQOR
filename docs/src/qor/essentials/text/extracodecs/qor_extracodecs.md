# qor_extracodecs module contract

The module translation unit for qor_extracodecs, the legacy-codecs module that
lives outside qor_codec. `ThisModule()` returns the module representation and,
on its first call, brings the legacy code pages the module provides into
service; today that is IBM437.

The code page instances and their registry entries are function-local statics
inside `ThisModule()`, so the whole set is constructed on first use and
destroyed at exit; each entry unregisters its page from the registry on
destruction. Because registration is a side effect of the first `ThisModule()`
call and the entries live in a shared library, a consumer must explicitly link
qor_extracodecs for the legacy codecs to register (CP-2): unlinked, the Mib
values are present in the enum but unregistered, and resolving one returns an
empty registry entry. The "registered when linked" case is asserted by the
codec tests, which link the module; the "unregistered when not linked" case is
a consumer concern, documented rather than unit-tested.

Registration keys are Mib values paired with the storage unit that matches
them; the legacy pages are single-byte and register under `char8_t`.

The build-number header is included only under NDEBUG because
`qor_pp_module_ver_string` embeds the build number in release builds only;
this matches the pattern used by the other module translation units.