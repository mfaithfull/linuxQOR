# qor_codec module contract

The module translation unit for qor_codec. `ThisModule()` returns the module
representation and, on its first call, brings every code page the codec module
provides into service: C, ASCII, UTF-8, UTF-16, UTF-32 and ISO 8859-1 through -4.

The code page instances and their registry entries are function-local statics
inside `ThisModule()`, so the whole set is constructed on first use and
destroyed at exit; each entry unregisters its page from the registry on
destruction. Because registration is a side effect of the first `ThisModule()`
call, any consumer that resolves a codec (`AbstractString::GetCodec`) before
the module has been initialised finds an empty registry and gets
`std::logic_error`.

Registration keys are Mib values paired with the storage unit that matches
them: C and ASCII under `char`, UTF-16 and UTF-32 under their own widths, and
the single-byte ISO pages plus UTF-8 under `char8_t`.

The build-number header is included only under NDEBUG because
`qor_pp_module_ver_string` embeds the build number in release builds only;
this matches the pattern used by the other module translation units.