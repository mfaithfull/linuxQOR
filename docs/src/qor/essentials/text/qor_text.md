# qor_text module contract

The module translation unit for qor_text. `ThisModule()` returns the module
representation; the code pages themselves no longer live here — they are
registered by `qor_codec` (see `docs/src/qor/essentials/text/codec/qor_codec.md`).

Codec resolution depends on `qor_codec`'s `ThisModule()` having run: the nine
page statics and their `CodePageRegEntry` registrations are function-local
statics inside `qor_codec`'s `ThisModule()`, constructed on first use and
destroyed at exit, each entry unregistering its page on destruction. Because
registration is a side effect of that first call, any consumer that resolves a
codec (`AbstractString::GetCodec`) before `qor_codec` has been initialised
finds an empty registry and gets `std::logic_error`.

Registration keys are Mib values paired with the storage unit that matches
them: C and ASCII under `char`, UTF-16 and UTF-32 under their own widths, and
the single-byte ISO pages plus UTF-8 under `char8_t`.

The build-number header is included only under NDEBUG because
`qor_pp_module_ver_string` embeds the build number in release builds only;
this matches the pattern used by the other module translation units.