# winqor_api_bthprops - the bthprops.cpl Bluetooth API

Intends to provide access to the `bthprops.cpl` (import library `Bthprops.lib`) Bluetooth entry points
as documented QOR wrappers: one stateless wrapper per entry point, no argument rewriting, no QOR-side
semantics. The wrapper layer keeps the SDK parameter types verbatim so callers see exactly what the
Windows API sees.

This is the Phase 2 api_layer module of `winqor_bluetooth` (see
`docs/future/winqor_bluetooth_design.md`, "API Wrapper Strategy"). It originally wrapped the
**category 1** radio surface only; it has since been expanded (per
`docs/future/bthprops_api_expansion_plan.md`) to cover the **category 3** device discovery, pairing,
service and selection APIs that `Bthprops.lib` also exports - but only the APIs the Windows SDK
actually declares (see "Internal exports not wrapped" below).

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

## Surface - 34 entry points across 8 functional areas

Every function below is declared by the Windows SDK in `bluetoothapis.h` (Windows Kits 10.0.26100.0),
so each wrapper carries an SDK-verbatim signature. `bthprops.cpl` exports 57 Bluetooth functions in
total; the 23 that the SDK does **not** declare are internal and are deliberately not wrapped (see
"Internal exports not wrapped" below).

| file | count | group |
|---|---|---|
| radio.cpp | 5 | radio enumeration (`BluetoothFindFirstRadio`, `BluetoothFindNextRadio`, `BluetoothFindRadioClose`), radio information (`BluetoothGetRadioInfo`), system state (`BluetoothIsConnectable`) |
| discovery.cpp | 7 | device enumeration (`BluetoothFindFirstDevice`, `BluetoothFindNextDevice`, `BluetoothFindDeviceClose`), device information (`BluetoothGetDeviceInfo`), discovery state (`BluetoothIsDiscoverable`, `BluetoothEnableDiscovery`, `BluetoothEnableIncomingConnections`) |
| management.cpp | 3 | device record (`BluetoothUpdateDeviceRecord`, `BluetoothRemoveDevice`), property sheet (`BluetoothDisplayDeviceProperties`) |
| authentication.cpp | 8 | authentication requests (`BluetoothAuthenticateDevice`, `BluetoothAuthenticateDeviceEx`, `BluetoothAuthenticateMultipleDevices`), registration (`BluetoothRegisterForAuthentication`, `BluetoothRegisterForAuthenticationEx`, `BluetoothUnregisterAuthentication`), responses (`BluetoothSendAuthenticationResponse`, `BluetoothSendAuthenticationResponseEx`) |
| service.cpp | 6 | SDP parsing (`BluetoothSdpEnumAttributes`, `BluetoothSdpGetAttributeValue`, `BluetoothSdpGetContainerElementData`, `BluetoothSdpGetElementData`, `BluetoothSdpGetString`), installed services (`BluetoothEnumerateInstalledServices`) |
| servicemgmt.cpp | 2 | service management (`BluetoothSetLocalServiceInfo`, `BluetoothSetServiceState`) |
| selection.cpp | 2 | device selection dialog (`BluetoothSelectDevices`, `BluetoothSelectDevicesFree`) |
| utility.cpp | 1 | version query (`BluetoothIsVersionAvailable`) |

### Return-check policy for the expanded surface

The existing checks in `returncheck.h` are reused; none were added. Beyond the radio decisions recorded
below, the expanded functions follow the same philosophy - do not raise on a legitimate outcome:

- `BoolCheck` where FALSE is unambiguously a failure: `BluetoothFindDeviceClose`,
  `BluetoothEnableDiscovery`, `BluetoothEnableIncomingConnections`, `BluetoothDisplayDeviceProperties`,
  `BluetoothSdpEnumAttributes`, `BluetoothUnregisterAuthentication`.
- `TSuccessCheck<DWORD>` where ERROR_SUCCESS (0) is the only success and any other code is a failure:
  `BluetoothGetDeviceInfo`, `BluetoothUpdateDeviceRecord`, `BluetoothRemoveDevice`, the authentication
  request/registration/response functions, `BluetoothSetLocalServiceInfo`, `BluetoothSetServiceState`,
  `BluetoothSdpGetElementData`.
- Raw `Library::Call` pass-through where a non-success result is a legitimate control-flow outcome the
  caller inspects: `BluetoothFindFirstDevice` / `BluetoothFindNextDevice` (NULL / FALSE =
  ERROR_NO_MORE_ITEMS), `BluetoothIsDiscoverable` / `BluetoothIsVersionAvailable` (FALSE = a legitimate
  state/answer), `BluetoothSelectDevices` (FALSE can be ERROR_CANCELLED), `BluetoothSelectDevicesFree`
  (FALSE = nothing to free), and the SDP queries whose non-success codes are legitimate
  (`BluetoothSdpGetAttributeValue` -> ERROR_FILE_NOT_FOUND, `BluetoothSdpGetContainerElementData` ->
  ERROR_NO_MORE_ITEMS, `BluetoothSdpGetString` / `BluetoothEnumerateInstalledServices` ->
  ERROR_MORE_DATA).

## Internal exports not wrapped

`bthprops.cpl` exports 57 Bluetooth functions, but only the 34 above are declared by the Windows SDK in
`bluetoothapis.h`. The remaining 23 are internal Microsoft APIs with **no signature in any SDK header**
(confirmed by grepping the full Windows Kits 10.0.26100.0 include tree; Wine and ReactOS list them as
`@ stub`). They are forwarded to `ext-ms-win-bluetooth-apis-internal-l1-1-0` and are not part of the
published surface, so wrapping them would require inventing signatures - which would violate this
module's SDK-verbatim principle and the project's "documented APIs only" scope decision
(`docs/future/winqor_bluetooth_design.md`). They are therefore deliberately not wrapped:

- `BluetoothDisconnectDevice`, `BluetoothAuthenticationAgent`
- Browse groups: `BluetoothFindFirstBrowseGroup`, `BluetoothFindNextBrowseGroup`, `BluetoothFindBrowseGroupClose`
- Class IDs: `BluetoothFindFirstClassId`, `BluetoothFindNextClassId`, `BluetoothFindClassIdClose`
- Profile descriptors: `BluetoothFindFirstProfileDescriptor`, `BluetoothFindNextProfileDescriptor`, `BluetoothFindProfileDescriptorClose`
- Protocol descriptor stacks: `BluetoothFindFirstProtocolDescriptorStack`, `BluetoothFindNextProtocolDescriptorStack`, `BluetoothFindProtocolDescriptorStackClose`
- Protocol entries: `BluetoothFindFirstProtocolEntry`, `BluetoothFindNextProtocolEntry`, `BluetoothFindProtocolEntryClose`
- Services: `BluetoothFindFirstService`, `BluetoothFindFirstServiceEx`, `BluetoothFindNextService`, `BluetoothFindServiceClose`
- COD mapping: `BluetoothMapClassOfDeviceToIconPath`, `BluetoothMapClassOfDeviceToString`

The advanced-enumeration phase of the expansion plan (browse groups / class IDs / profile descriptors /
protocol descriptors / services) is therefore entirely internal and was not implemented; there is no
`advanced.h` / `advanced.cpp`.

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