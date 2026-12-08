# winqor_api_registry - the advapi32.dll registry close API

Intends to provide access to the advapi32.dll registry entry points as documented QOR wrappers: one stateless
wrapper per entry point, no argument rewriting, no QOR-side semantics. The wrapper layer keeps the SDK parameter
types verbatim so callers see exactly what the Windows API sees.

advapi32.dll is a normal (not implicitly linked) Windows DLL: the module binds its entry points the same way
`winqor_api_kernel` does - `qor_pp_useswinapi(advapi32, Name)` resolves the symbol from the image loaded in the
process at call time (`GetModuleHandle` + `GetProcAddress`), so there is no import library and no build-time
dependency on advapi32.dll. The caller must ensure advapi32.dll is loaded (it is, in every Windows process); a
null function pointer throws the deterministic "Missing library function." issue before any call.
`winqor_api_kernel` is a link dependency because `Win32ErrorHandler` (the call-site exception filter every wrapper
runs under) lives there.

## Surface - 1 entry point (close-only minimum, D148)

Per `docs/agent/decisions/D148.md`, this library wraps exactly one member: `RegCloseKey`. Registry value
read/write and the rest of the advapi32 registry family stay out of scope - a future library if ever needed. The
close-only scope exists so the `RegKey` RAII type in `winqor_devices` (`io/devices/regkey.h`) can close the
eleven `HKEY`-returning Setup members (device, interface and class reg keys) that later phases wrap; `RegKey` is
a close-handle, not a registry API.

| file | count | group |
|---|---|---|
| winqor_api_registry.cpp | 1 | registry handle close (`RegCloseKey`) |

Class: `qor::win::api::RegistryApi` (`class qor_pp_module_interface(QOR_WINAPIREGISTRY)`), namespace
`qor::win::api`. No library base, no Init/Term, no QOR state: the module is a pure API surface. The SDK handle
type (`HKEY`) is `::`-qualified in the header on purpose - the SDK type is what the call expects.

## Decisions taken while implementing (8 Dec 2026)

- **Return-check policy: `LSTATUS` -> `CheckReturn<LSTATUS, TSuccessCheck<LSTATUS>>`.** The SDK declares
  `RegCloseKey` at `winreg.h:244` as `LSTATUS APIENTRY RegCloseKey(_In_ HKEY hKey)`. `LSTATUS` (long) signals
  success with `ERROR_SUCCESS` (0), so the precise check is `TSuccessCheck<LSTATUS>` (passes on 0). A `BOOL`
  declaration with `BoolCheck` would be wrong: `BoolCheck` passes on nonzero, which inverts the success test for
  an LSTATUS return. This is the D163 correction; `returncheck.h` is unchanged (`TSuccessCheck` is already a
  template).
- **`RegCloseKey` is not an SDK macro.** Verified against Windows Kits 10.0.26100: `winreg.h` defines no
  `#define RegCloseKey`, so the bare export name binds directly with `qor_pp_useswinapi(advapi32, RegCloseKey)`
  and no `#undef` is needed. (Contrast `RegOpenKeyEx`/`RegQueryValueEx`, which are A/W macros - out of scope here.)