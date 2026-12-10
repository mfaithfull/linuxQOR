# winqor_api_bthprops - the bthprops.cpl Bluetooth radio enumeration API

Intends to provide access to the `bthprops.cpl` (import library `Bthprops.lib`) Bluetooth radio
enumeration and information entry points as documented QOR wrappers: one stateless wrapper per entry
point, no argument rewriting, no QOR-side semantics. The wrapper layer keeps the SDK parameter types
verbatim so callers see exactly what the Windows API sees.

This is the Phase 2 api_layer module of `winqor_bluetooth` (see
`docs/future/winqor_bluetooth_design.md`, "API Wrapper Strategy"). It wraps the **category 1** radio
surface only - the local Bluetooth radios wired into this host - and deliberately excludes the
category 2 / category 3 discovery, pairing and service APIs that `Bthprops.lib` also exports.

## Runtime binding - no static link dependency

`bthprops.cpl` is a normal (not implicitly linked) Windows DLL. The module binds its entry points the
same way `winqor_api_kernel` does - `qor_pp_useswinapi(bthprops.cpl, Name)` resolves the symbol from
the image loaded in the process at call time (`GetModuleHandle` + `GetProcAddress`), so there is **no
import library and no build-time dependency on `Bthprops.lib` / `bthprops.cpl`**.

The DLL is not loaded by the process on its own, so the module bootstrap
(`winqor_api_bthprops.cpp`) calls `::LoadLibrary(TEXT("bthprops.cpl"))` once at static-init time - the
same shape as `winqor_api_setup` loading `setupapi` and `winqor_api_registry` loading `advapi32`. A null
function pointer throws the deterministic "Missing library function." issue before any call.

`winqor_api_kernel` is a link dependency of this library because `Win32ErrorHandler` (the call-site
exception filter every wrapper runs under) lives there.

## DLL name - bthprops.cpl, not bthprops.dll

The Microsoft function documentation lists the DLL as `bthprops.cpl` for these entry points, and that
is the loadable image name: `LoadLibrary("bthprops.dll")` fails (no such file), while
`LoadLibrary("bthprops.cpl")` resolves. The wrapper therefore binds and loads `bthprops.cpl`.

## Wide-only API

The radio entry points in `bluetoothapis.h` have **no A/W variants** - there is no
`BluetoothFindFirstRadioA`/`W` pair to split. They are wide-only: the output structures carry wide
strings (`BLUETOOTH_RADIO_INFO::szName` is `WCHAR[BLUETOOTH_MAX_NAME_SIZE]`, 248), and the SDK declares
the radio functions once with the bare name. So each wrapper binds the single bare export name with
`qor_pp_useswinapi`; there is no `qor_pp_useswinapiAW` selection and no `qor_pp_unicode`-dependent
member name. This contrasts with the setupapi A/W families, which needed per-variant wrappers.

## Surface - 5 entry points (radio enumeration, information, system state)

| file | count | group |
|---|---|---|
| radio.cpp | 5 | radio enumeration (`BluetoothFindFirstRadio`, `BluetoothFindNextRadio`, `BluetoothFindRadioClose`), radio information (`BluetoothGetRadioInfo`), system state (`BluetoothIsConnectable`) |

Class/namespace: `qor::win::api::BthProps` (free functions, each carrying
`qor_pp_module_interface(QOR_WINDOWSAPITHPROPS)` for DLL export/import). No library base, no Init/Term,
no QOR state: the module is a pure API surface. SDK structure and scalar types
(`BLUETOOTH_FIND_RADIO_PARAMS`, `PBLUETOOTH_RADIO_INFO`, `BOOL`, `DWORD`) are `::`-qualified / SDK-spelled
in the header on purpose - the SDK type is what the call expects.

### Handle spelling

The handle entry points are declared with `void*` where the SDK uses `HANDLE` /
`HBLUETOOTH_RADIO_FIND`. This is not a widening: the SDK itself declares both as typedefs over `void*`
(`winnt.h:712` `typedef void *HANDLE;`, and `bluetoothapis.h:103` `typedef HANDLE HBLUETOOTH_RADIO_FIND;`),
so `void*` is the SDK-equivalent spelling and keeps the handles opaque at the api_layer boundary. The
radio out-parameter (`HANDLE* phRadio`) stays an SDK pointer-to-handle (`HANDLE*` == `void**`), because
the SDK writes the radio handle through that pointer; a plain `void*` could not accept `&hRadio`.

### Function signatures (SDK-verbatim, bluetoothapis.h)

```cpp
HBLUETOOTH_RADIO_FIND BluetoothFindFirstRadio( const BLUETOOTH_FIND_RADIO_PARAMS* pbtfrp, HANDLE* phRadio );
BOOL                  BluetoothFindNextRadio ( HBLUETOOTH_RADIO_FIND hFind,          HANDLE* phRadio );
BOOL                  BluetoothFindRadioClose( HBLUETOOTH_RADIO_FIND hFind );
DWORD                 BluetoothGetRadioInfo  ( HANDLE hRadio,                        PBLUETOOTH_RADIO_INFO pRadioInfo );
BOOL                  BluetoothIsConnectable ( HANDLE hRadio );
```

`BluetoothIsConnectable` takes a `HANDLE hRadio` (`_In_opt_`) per `bluetoothapis.h:1268`; the design
document's parameterless sketch is a simplification and the wrapper carries the real parameter.

## Decisions taken while implementing

- **Return-check policy reuses the existing checks; `returncheck.h` is unchanged.**
  - `BluetoothFindFirstRadio` and `BluetoothFindNextRadio` are raw `Library::Call` pass-throughs with no
    `CheckReturn`. A `NULL` / `FALSE` result is the normal enumeration stop (`ERROR_NO_MORE_ITEMS` when
    no radios are present or none remain), not a failure, so raising on it would be wrong - the same
    decision the setup module took for `SetupDiEnumDeviceInfo` / `SetupDiEnumDeviceInterfaces`. The caller
    inspects the returned handle / BOOL and `GetLastError`.
  - `BluetoothFindRadioClose` -> `CheckReturn<BOOL, BoolCheck>`; `FALSE` is a genuine failure (close failed).
  - `BluetoothGetRadioInfo` -> `CheckReturn<DWORD, TSuccessCheck<DWORD>>`; `ERROR_SUCCESS` (0) is success,
    any other Win32 code is a failure. This mirrors the registry module's `TSuccessCheck<LSTATUS>` choice
    for a success-is-zero return, not `BoolCheck` (which would invert the test).
  - `BluetoothIsConnectable` is a raw `Library::Call` pass-through: `FALSE` means "not connectable" (a
    legitimate radio state) as well as "call failed", so it is not checked with `BoolCheck`.

## Compile definition

`QOR_WINDOWSAPITHPROPS` - the module interface define for `qor_pp_module_interface`. Defined `PRIVATE`
to this library, so consumers (e.g. `winqor_bluetooth`) see `qor_pp_import` and the producer sees
`qor_pp_export`.