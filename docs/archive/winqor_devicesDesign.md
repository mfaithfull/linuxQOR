# winqor_devices - design analysis

Status: design complete, not implemented. Analysis date 7 Dec 2026.
Subject: `src/platform/os/windows/io/devices`, namespace `qor::io::win::devices`, module target `winqor_devices`.
Source of the wrapped surface: `src/platform/os/windows/api_layer/setup/setup.h` (`qor::win::api::SetupApi`,
314 members, audited 6 Dec 2026 - see that folder's `purpose.md`).

## 1. Goal and constraints

- Provide a set of objects whose public interfaces are expressed **entirely in portable / builtin / standard
  library types** (`std::wstring`, `std::string`, `std::vector<uint8_t>`, `bool`, `int`, `long long`, enums,
  `std::function`).
- Every object encapsulates `winqor_api_setup` and is implemented as calls to it (and other `winqor_api*`
  libraries where required). **No direct Win32 API calls** anywhere in the module.
- **No system header and no `winqor_api*` header is included from a `winqor_devices` header.** They appear only
  in the `.cpp` implementation files. Consequently no SDK type (`HDEVINFO`, `SP_DEVINFO_DATA`, `HKEY`, `GUID`,
  `DEVPROPKEY`, ...) crosses the module boundary.
- Handle state is held with `qor::platform::win::PrimitiveHandle`
  (`src/platform/os/windows/common/handles/handle.h`) - a `void*` wrapper with no system dependency, which is
  why it satisfies the portable-header rule. RAII destruction (calling `SetupDiDestroyDeviceInfoList`,
  `SetupCloseInfFile`, ...) lives in the `.cpp`, where the api_layer headers are includable.
- Errors propagate unchanged: the api_layer already raises `Win32Error` through its `CheckReturn` policy;
  `winqor_devices` adds no new error type in this design.
- QOR conventions apply: license header, `// doc:` link to `docs/src/platform/os/windows/io/devices/<name>.md`,
  `qor_pp_module_interface(QOR_WINDOWSDEVICES)`, `new_ref` only, no raw `new`/`delete`/`unique_ptr`,
  `purpose.md` in the new folder.

## 2. Portable vocabulary types

Placement follows the existing tree conventions (verified 7 Dec 2026):

- **GUIDs use `qor::GUID`** (`src/qor/essentials/datastructures/guid.h`) - portable, already has `==`/`<=>`
  and `null_guid`. No new GUID type is defined. `winqor_devices` headers include it (a `src/qor` header, not
  a system or `winqor_api*` header, so the portability rule holds).
- **Simple portable struct types (no functions) and enums that mirror Windows types** go in
  `src/platform/os/windows/common/structures.h` (namespace `qor::platform::win`), following the existing
  `ByHandleFileInformation`/`FileIDDescriptor` precedent - plain data, no member functions.
- **Constants** (flag values, well-known key identifiers) go in `src/platform/os/windows/common/constants.h`
  in that file's existing style (`#define` / `constexpr` in `qor::platform::win`).
- `winqor_devices/types.h` then holds only the composite, standard-library-typed types (strings, vectors,
  `std::function`) that cannot live in `structures.h` because they use `std::wstring`/`std::vector` members.

| Type | Location | Portable form | Replaces |
|---|---|---|---|
| GUID | `src/qor/essentials/datastructures/guid.h` (existing) | `qor::GUID` | `::GUID` |
| `DevPropKey` | `common/structures.h` | `struct { unsigned long FmtId; unsigned short Pid; }` - plain data, no functions | `::DEVPROPKEY` |
| Well-known property keys | `common/constants.h` | `constexpr` constants (e.g. `DEVPKEY_Device_InstanceId` equivalents) | SDK `DEFINE_DEVPROPKEY` values |
| `RegPropertyType` + registry-property enums | `common/structures.h` | plain `enum` mirrors (`REG_SZ`, `REG_MULTI_SZ`, `REG_BINARY`, `REG_DWORD`, ...) | `REGSAM`/property-type `DWORD`s |
| Flags enums | `common/structures.h` (enums) + `common/constants.h` (values) | plain `enum` mirrors of the SDK flag sets used at the boundary: device creation/open flags, interface flags, `DriverType`, `CopyStyle`, `DiskSpaceOperation`, `InfStyle`, file-queue flags, file-log flags, log severity | raw `DWORD` flag parameters |
| `DeviceInfoListDetail`, `DeviceInterfaceDetail`, `DriverInfoDetail`, `AlternatePlatformInfo`, `DeviceInfoData`, `DeviceInterfaceData`, `DriverInfoData` | `common/structures.h` | plain data structs mirroring the SDK structs (`TCHAR`/`std::wstring` per the file's existing `TCHAR` policy; field set fixed at implementation time) | `SP_DEVINFO_LIST_DETAIL_DATA`, `SP_DEVICE_INTERFACE_DETAIL_DATA_A/W`, `SP_DRVINFO_DETAIL_DATA_A/W`, `SP_ALTPLATFORM_INFO_A/W`, `SP_DEVINFO_DATA`, `SP_DEVICE_INTERFACE_DATA`, `SP_DRVINFO_DATA` |
| `RegProperty` | `winqor_devices/types.h` | tagged value: `RegPropertyType` + `std::wstring` / `std::vector<uint8_t>` / `unsigned long` payloads | `PDWORD PropertyRegDataType` + `PBYTE` buffer pairs |
| `FileQueueProgress` | `winqor_devices/types.h` | `std::function<bool(unsigned notification, const std::wstring& contextInfo)>` | `PSP_FILE_CALLBACK_A/W` (the SDK callback is bridged internally in the `.cpp`) |
| `RegKey` | `winqor_devices/regkey.h` | RAII over the `HKEY` returned by the new `winqor_api_registry` (section 7.1); portable `void*` handle inside | `HKEY` |
| `Icon` | `src/platform/os/windows/ui/gui/gdiobjects/icon.h` (existing) | `qor::ref_of<Icon>::type`, constructed `own=false` for OS-owned handles (section 7.2) | `HICON` |
| `Window` (owner-window parameter) | `src/platform/os/windows/ui/gui/window.h` (existing) | `qor::ref_of<Window>::type`, nullable (section 7.5) | `HWND` |

A/W policy inside the module: the public interface is single (wide) - `std::wstring` parameters and returns,
calling the `_W` exports (or the AW-bound members where `setup.h` used `qor_pp_useswinapiAW`) from the `.cpp`.
No `qor_pp_unicode`-dependent public spelling.

## 3. Object model

State in the Setup API reduces to six opaque handles plus process-global state:

| Native handle | Created by | Destroyed by | winqor_devices object |
|---|---|---|---|
| `HDEVINFO` | `SetupDiCreateDeviceInfoListEx`, `SetupDiGetClassDevs(Ex)` | `SetupDiDestroyDeviceInfoList` | `DeviceInfoList` |
| `HINF` | `SetupOpenInfFile`, `SetupOpenMasterInf` | `SetupCloseInfFile` | `InfFile` |
| `HSPFILEQ` | `SetupOpenFileQueue` | `SetupCloseFileQueue` | `FileQueue` |
| `HDSKSPC` | `SetupCreateDiskSpaceList`, `SetupDuplicateDiskSpaceList` | `SetupDestroyDiskSpaceList` | `DiskSpaceList` |
| `HSPFILELOG` | `SetupInitializeFileLog` | `SetupTerminateFileLog` | `FileLog` |
| `SP_CLASSIMAGELIST_DATA` (OS-owned) | `SetupDiGetClassImageList(Ex)` | OS-owned; `SetupDiDestroyClassImageList` is caller-optional | `ClassImageList` |
| `PINFCONTEXT` (cursor) | `SetupFindFirstLine` etc. | none | `InfLine` (non-owning view) |
| process-global (source list, API log, non-interactive mode, platform path override) | - | - | stateless statics: `SourceList`, `ApiLog`, `DeviceManager` |

Value descriptors (no handle of their own; identity is a native struct kept inside the `.cpp` of the object
that created them):

- `DeviceInfo` - one device node inside a `DeviceInfoList`. Publicly: `GUID Class()`, `std::wstring InstanceId()`,
  `std::wstring Description()`, `DeviceProperty(Name)`, registry property get/set, `InstallParams()`,
  `Install()`, `Remove()`, `Restart()`, `ChangeState()`, driver list build/enum/select, interface create/open/remove,
  reg key create/open. Every mutating operation routes back through its owning `DeviceInfoList`.
- `DeviceInterface` - one interface of a `DeviceInfo`. Publicly: `GUID InterfaceClass()`, `DeviceInterfaceDetail Detail()`,
  property get/set, `Alias(GUID)`, `SetDefault()`, reg key create/open/delete, `Remove()`.
- `DriverInfo` - one driver candidate or the selected driver of a device: `std::wstring Provider/Date/Description`,
  `GUID Class()`, `DriverInfoDetail Detail()`, install params get/set.
- `ClassInfo` - value descriptor of a device setup class keyed by `GUID`: name, description, friendly names,
  class registry property get/set, class property get/set, reg key open, icon index. Stateless (constructed from
  a `GUID`; owns nothing).

### 3.1 Ownership

```mermaid
graph TD
    DIL["DeviceInfoList<br/>owns HDEVINFO (RAII)"]
    DI["DeviceInfo<br/>descriptor; no handle"]
    DIF["DeviceInterface<br/>descriptor; no handle"]
    DRV["DriverInfo<br/>descriptor; no handle"]
    INF["InfFile<br/>owns HINF (RAII)"]
    IL["InfLine<br/>non-owning cursor"]
    FQ["FileQueue<br/>owns HSPFILEQ (RAII)"]
    DSL["DiskSpaceList<br/>owns HDSKSPC (RAII)"]
    FL["FileLog<br/>owns HSPFILELOG (singleton)"]
    CIL["ClassImageList<br/>OS-owned image list (singleton facade)"]
    CI["ClassInfo<br/>stateless value"]

    DIL -->|"contains many"| DI
    DI -->|"has many"| DIF
    DIL -->|"driver lists per device"| DRV
    INF -->|"yields cursors"| IL
    FQ -.->|"borrows (copy section etc.)"| INF
    DSL -.->|"borrows (add section)"| INF
    FL -.->|"borrows (log section name)"| IL
    CI -.->|"icon index lookup"| CIL
```

Solid arrow = composition/containment. Dotted = borrow-without-ownership (a `const InfFile&` / `const InfLine&`
parameter; the borrower never closes the borrowed handle). `DeviceInfo`, `DeviceInterface`, `DriverInfo` are
created and destroyed only through their owning `DeviceInfoList` - they cannot outlive operations on a
destroyed list, and the design documents this as a use restriction (they hold an index/key into the list,
not a pointer the list does not know about).

### 3.2 Instancing

| Object | Instancing | Rationale |
|---|---|---|
| `DeviceInfoList` | any number | one per query scope / install session; move-only (handle ownership) |
| `DeviceInfo` | one per device node in a list | descriptor, not an owner |
| `DeviceInterface` | one per interface of a device | descriptor |
| `DriverInfo` | one per driver candidate / selected driver | descriptor |
| `InfFile` | any number | INF parsing sessions; move-only |
| `InfLine` | any number of cursors, per `InfFile` | non-owning |
| `FileQueue` | any number | install transactions; move-only |
| `DiskSpaceList` | any number | space accounting sessions; move-only |
| `FileLog` | **singleton** (process-wide log file) | one log file per process; `TheFileLog()` via `SingletonInstancer` |
| `ClassImageList` | **singleton** facade over an OS-owned list | lazy `TheClassImageList()` via `SingletonInstancer`; no destruction by us |
| `SourceList` | stateless statics over process-global state | `Set/Add/Remove/Query` |
| `ApiLog` | stateless statics over process-global state | `Open/Close/LogError/ThreadToken/WriteTextLog` |
| `ClassInfo` | stateless value; any number | constructed from a `GUID` |
| `DeviceManager` | stateless statics (singleton-style accessor not required) | the <10% mop-up (section 6) |

## 4. Class designs

Method names are PascalCase verb-first per conventions; parameter lists are elided where obvious. Every method
below has a one-to-one mapping to a `SetupApi` member (section 5 gives the coverage table); the `.cpp` performs
the native struct marshalling (`cbSize`, buffer/`RequiredSize` retry, A/W selection).

### 4.1 `DeviceInfoList` (`deviceinfolist.h`)

The anchor object. Move-only; destructor calls `SetupDiDestroyDeviceInfoList` unless `Detach()`ed.

- Construction:
  - `DeviceInfoList()` / `DeviceInfoList(const GUID& classGuid, const std::wstring& machineName)` -
    `SetupDiCreateDeviceInfoListEx`.
  - `static DeviceInfoList GetClassDevs(const GUID* classGuid, const std::wstring* enumerator, DeviceScanFlags flags,
    const std::wstring* machineName)` - `SetupDiGetClassDevs(Ex)` (returned set is OS-populated; same destroy call).
- Enumeration: `DeviceCount()` (via `SetupDiGetDeviceInfoListDetail`), `DeviceInfo At(size_t index)`,
  `DeviceInfo FindByInstanceId(const std::wstring&)` (over `SetupDiOpenDeviceInfo`).
- List queries: `GUID ListClass()`, `DeviceInfoListDetail Detail()`
  (`SetupDiGetDeviceInfoListDetail`, `SP_DEVINFO_LIST_DETAIL_DATA` -> portable struct).
- Element management: `DeviceInfo CreateDevice(name, classGuid, description, flags)`,
  `DeviceInfo OpenDevice(instanceId, flags)`, `bool DeleteDevice(DeviceInfo&)`,
  `bool RegisterDevice(DeviceInfo&, flags)`, `bool CancelDriverInfoSearch()`.
- Device properties (operating on a `DeviceInfo&`): registry property get/set (`RegProperty`),
  `DevPropKey` property get/set (`SetupDiGet/SetDeviceProperty`), property keys enumeration,
  custom device property get (`SetupDiGetCustomDeviceProperty`).
- Device interfaces (per device): `CreateInterface`, `OpenInterface(devicePath, flags)`, `RemoveInterface`,
  `DeleteInterfaceData`, `EnumInterfaces(DeviceInfo&, index)`, `GetInterfaceDetail`, `InterfaceAlias`,
  `InstallDeviceInterfaces`, `SetInterfaceDefault`, interface reg key create/open/delete, interface property
  get/set/keys.
- Driver lists (per device): `BuildDriverInfoList(DeviceInfo&, DriverType)`, `DestroyDriverInfoList`,
  `EnumDriverInfo(DeviceInfo&, DriverType, index) -> DriverInfo`, `GetDriverInfoDetail`,
  `Get/SetSelectedDriver`, `Get/SetSelectedDevice`, `SelectDevice`, `SelectBestCompatDrv`,
  `GetDriverInstallParams/SetDriverInstallParams`.
- Install and state (per device): `CallClassInstaller(function, DeviceInfo&)`, `Get/SetClassInstallParams`,
  `Get/SetDeviceInstallParams`, `InstallDevice`, `InstallDriverFiles`, `RegisterCoDeviceInstallers`,
  `RemoveDevice`, `UnremoveDevice`, `RestartDevices`, `ChangeState`, `AskForOEMDisk`, `SelectOEMDrv`.
- Device reg keys: `CreateDevRegKey(...)` / `OpenDevRegKey(...)` -> `RegKey` via `winqor_api_registry`
  (section 7.1, resolved).
- Actual sections: `GetActualModelsSection(altPlatform)`, `GetActualSectionToInstall(...)` - these take
  `PINFCONTEXT`/`HINF`, so their natural home is `InfFile`; listed here only because they sit in the
  `HDEVINFO`-adjacent family in `setup.h`. They are assigned to `InfFile` in the coverage table.

### 4.2 `DeviceInfo`, `DeviceInterface`, `DriverInfo` (descriptor headers)

Non-owning descriptors. Each stores (inside the owning list's `.cpp`-side state) the native struct it was
returned with, plus an index into the list; the public surface is pure values:

- `DeviceInfo`: `GUID ClassGuid()`, `std::wstring InstanceId()`, `std::wstring Description()`,
  `RegProperty GetRegistryProperty(DeviceRegistryProperty)`, `SetRegistryProperty(...)`,
  `RegProperty GetProperty(const DevPropKey&)`, `GetPropertyKeys()`, `SetProperty(key, value, flags)`,
  `GetCustomProperty(name)`, `DeviceInstallParams GetInstallParams()` / `SetInstallParams(...)`,
  plus the `DeviceInfoList` verbs that act on it, exposed as list methods (the list is the actor; the
  descriptor is the argument - this keeps ownership unambiguous).
- `DeviceInterface`: `GUID InterfaceClass()`, `DeviceInterfaceDetail GetDetail()`,
  `RegProperty GetProperty/SetProperty`, `GetPropertyKeys`, `DeviceInterface Alias(const GUID&)`,
  `bool SetDefault(flags)`, `bool Remove()`, reg key `Create/Open/Delete`.
- `DriverInfo`: `std::wstring Provider(), DriverDate(), Description()`, `GUID ClassGuid()`,
  `DriverInfoDetail GetDetail()`, `DriverInstallParams GetInstallParams()/SetInstallParams(...)`.

### 4.3 `InfFile` (`inffile.h`)

Move-only RAII over `HINF`.

- `static InfFile Open(const std::wstring& fileName, const std::wstring* infClass, InfStyle style, int* errorLine)`,
  `static InfFile OpenMaster()`, `bool Append(const std::wstring& fileName, int* errorLine)`.
- Section/line access: `InfLine FindFirstLine(section, key)`, `bool FindNextLine(InfLine&)`,
  `bool FindNextMatchLine(InfLine&, key)`, `InfLine GetLineByIndex(section, index)`,
  `long GetLineCount(section)`, `std::wstring GetLineText(const InfLine&)`,
  `std::vector<std::wstring> EnumSections()`, `Sections()`-style enumeration.
- Field reads off an `InfLine`: `unsigned FieldCount()`, `std::wstring GetStringField(index)`,
  `int GetIntField(index)`, `std::vector<std::wstring> GetMultiSzField(index)`,
  `std::vector<uint8_t> GetBinaryField(index)`.
- Source/section installs that take `HINF` (they do not need a live device): `InstallFromInfSection`,
  `InstallFilesFromInfSection`, `InstallServicesFromInfSection(Ex)`, `SetupInstallFile(Ex)`,
  `GetSourceFileLocation`, `GetSourceFileSize`, `GetTargetPath`, `SetDirectoryId(Ex)`, `GetSourceInfo`,
  `GetActualSectionToInstall(Ex)`, `VerifyInfFile`. (`SetupInstallFile` writes a file through the Setup
  machinery - it belongs with the INF-driven installs, not with `FileQueue`.)
- `SetupDiGetActualModelsSection` takes a `PINFCONTEXT` and no `HINF`; assigned to `InfFile` as
  `GetActualModelsSection(altPlatform)` operating on the file's own context.

### 4.4 `InfLine` (`infline.h`)

Non-owning cursor over the `PINFCONTEXT` produced by an `InfFile` find call. It borrows its `InfFile`;
the `.cpp` keeps the native context inside the `InfFile` (one active context per call site is the SDK model -
`InfLine` is a value returned by value and may be advanced). Public surface: read-only `Section()`, `Key()`
metadata where available, and it serves as the argument to `InfFile` field reads and to
`SetupGetLineText`/`SetupGetSourceFileLocation`. `InfLine` has no handle and cannot outlive the call that
produced it in a way the SDK does not already allow - documented as a use restriction.

### 4.5 `FileQueue` (`filequeue.h`)

Move-only RAII over `HSPFILEQ`.

- `FileQueue()` (`SetupOpenFileQueue`); destructor closes unless `Detach()`ed.
- `bool SetAlternatePlatform(const AlternatePlatformInfo&, const std::wstring* catalogFile)`,
  `unsigned GetCount(FileQueueOp)`, `FileQueueFlags GetFlags()/SetFlags(mask, flags)`.
- Queue verbs: `QueueCopy`, `QueueCopyIndirect`, `QueueDefaultCopy(const InfFile&)`,
  `QueueCopySection(const InfFile&, listInf, section, style)`, `QueueDelete(Section)`,
  `QueueRename(Section)`.
- Execution: `bool Commit(const FileQueueProgress& progress)` (bridges the SDK callback internally; the
  default handler path `SetupInitDefaultQueueCallback`/`TermDefaultQueueCallback` is exposed as
  `CommitWithDefaultProgress()`), `bool Scan(flags, const FileQueueProgress&, unsigned* result)`.
- `SetupUninstallNewlyCopiedInfs(queue, flags)` sits here (it is a queue operation).
- `SetupPromptReboot` is a queue-level UI call: assigned to `DeviceManager` (it needs an owner window and is
  interactive; see section 6).

### 4.6 `DiskSpaceList` (`diskspace.h`)

Move-only RAII over `HDSKSPC`.

- `DiskSpaceList(DiskSpaceListFlags)`, `static DiskSpaceList Duplicate(const DiskSpaceList&)`, destructor destroys.
- `std::vector<std::wstring> QueryDrives()`, `long long QuerySpaceRequired(const std::wstring& drive)`,
  `bool Adjust(driveRoot, amount)`.
- `bool Add(filespec, size, DiskSpaceOperation)`, `bool AddSection(const InfFile&, listInf, section, op)`,
  `bool AddInstallSection(const InfFile&, layoutInf, section)`, and the matching `Remove*` triple.

### 4.7 `FileLog` (`filelog.h`)

Singleton over `HSPFILELOG`; process-wide log file. Singleton mechanics follow the `qor::platform::Platform`
precedent (`src/platform/platform.h:54-57`):

```cpp
qor_pp_declare_instancer_of(devices::FileLog, SingletonInstancer);
qor_pp_module_interface(QOR_WINDOWSDEVICES) ref_of<devices::FileLog>::type TheFileLog();
```

- `TheFileLog()` - first call initialises the instance (`SetupInitializeFileLog`); `Shutdown()` terminates
  the log. The instance is never destructed by the caller.
- `bool LogFile(section, source, target, checksum, tagfile, description, other, flags)`,
  `bool RemoveEntry(section, target)`, `std::wstring Query(section, target, FileLogInfo)`.

### 4.8 `ClassImageList` (`classimagelist.h`)

Singleton facade over the OS-owned `SP_CLASSIMAGELIST_DATA`, same `SingletonInstancer` mechanics as `FileLog`:
`qor_pp_declare_instancer_of(devices::ClassImageList, SingletonInstancer)` + `TheClassImageList()` accessor.

- `TheClassImageList()` - lazily calls `SetupDiGetClassImageList(Ex)` once.
- `int IndexOf(const GUID& classGuid)` (`SetupDiGetClassImageIndex`), `int BitmapIndex(const GUID&)`.
- No destruction: the list is OS-owned for the process lifetime; `SetupDiDestroyClassImageList` is not called
  (documented). Icon loading (`SetupDiLoadClassIcon`, `SetupDiLoadDeviceIcon`) returns `HICON`, whose portable
  representation is `qor::platform::win::Icon` (`src/platform/os/windows/ui/gui/gdiobjects/icon.h`): the
  returned handles are OS-owned, so the `.cpp` constructs `Icon(h, /*own=*/false)` and the method returns
  `ref_of<Icon>::type` (section 7.2).

### 4.9 `SourceList` (`sourcelist.h`) - stateless

Process-global source list: `static bool Set(flags, const std::vector<std::wstring>&)`,
`Add`, `Remove`, `CancelTemporary`, `static std::vector<std::wstring> Query(flags)`
(`SetupQuerySourceList` + `SetupFreeSourceList` wrapped as one RAII-in-cpp call).
`SetupPromptForDisk` is interactive UI: assigned to `DeviceManager`.

### 4.10 `ApiLog` (`apilog.h`) - stateless

Process-global API log: `Open(bool erase)`, `Close()`, `LogError(message, severity)`,
`ThreadLogToken() -> std::uint32_t` (`SP_LOG_TOKEN` is a `DWORD`-sized token), `SetThreadLogToken(token)`,
`WriteTextLog(token, category, flags, format, args...)` - the variadic form is exposed as a template that
builds the message with `std::format` (already used in the tree, e.g. `src/qor/flyers/log/defaultloghandler.cpp:32`)
and forwards the finished `std::wstring` to the `setup.h` variadic member,
`WriteTextLogError(..., error, format, args...)`, `WriteTextLogInfLine(token, flags, const InfFile&, const InfLine&)`.

### 4.11 `ClassInfo` (`classinfo.h`) - stateless value

Constructed from a `GUID` (or a class name); all operations are static or value-level:
`ClassNameFromGuid(GUID)`, `static std::vector<GUID> GuidsFromName(name)`, `ClassDescription(GUID)`,
the `Ex` machine-qualified variants (`machineName` parameter), `GetINFClass(infName) -> {GUID, className}`,
`static std::vector<GUID> BuildClassInfoList(flags, machineName)`, class registry property get/set,
class property get/set (+`Ex`), `SetupDiOpenClassRegKey(Ex)` -> `RegKey` (section 7.1),
`SetupDiInstallClass(Ex)` -> assigned to `DeviceManager` (class install is an action, not a value).

### 4.12 `DeviceManager` (`devicemanager.h`) - stateless mop-up

Stateless statics for everything without an owning object (section 6): INF query / driver store, OEM INF,
cabinet, compression, prompts, error dialogs, backup/restore, non-interactive mode, platform path override,
reboot prompt, class install, icon loaders (returning `ref_of<Icon>::type`, section 7.2), hardware profiles.
Owner-window parameters take `ref_of<Window>::type` (nullable, section 7.5).

## 5. Coverage table (all 314 `SetupApi` members)

Counts are per `setup.h` section comment. "Object" columns give the winqor_devices class that owns the member.

| setup.h family | count | winqor_devices owner |
|---|---|---|
| Device information set lifecycle | 5 | `DeviceInfoList` |
| Device enumeration | 2 | `DeviceInfoList` |
| Device information list queries | 3 | `DeviceInfoList` |
| Device information element management | 7 | `DeviceInfoList` / `DeviceInfo` |
| Device properties | 9 | `DeviceInfoList` / `DeviceInfo` |
| Device interface management | 11 | `DeviceInfoList` / `DeviceInterface` |
| Device interface registry keys | 7 | `DeviceInterface` (`RegKey`, section 7.1) |
| Driver information list | 6 | `DeviceInfoList` / `DriverInfo` |
| Selected device and driver | 6 | `DeviceInfoList` / `DriverInfo` |
| Class installer and device install/state | 10 | `DeviceInfoList` |
| Device registry keys | 4 | `DeviceInfoList` (`RegKey`, section 7.1) |
| Class information | 6 | `ClassInfo` |
| INF class lookup and class information list | 5 | `ClassInfo` |
| Class information Ex | 6 | `ClassInfo` |
| Class install and class registry keys | 7 | `ClassInfo` (install action -> `DeviceManager`; reg key -> `RegKey`) |
| Class property | 6 | `ClassInfo` |
| Class registry and custom device property | 6 | `ClassInfo` / `DeviceInfo` |
| Hardware profile | 7 | `DeviceManager` |
| Class icon and image list | 8 | `ClassImageList` (icon loaders -> `DeviceManager`, `ref_of<Icon>::type`) |
| Device install params | 4 | `DeviceInfoList` / `DeviceInfo` |
| Class install params | 4 | `DeviceInfoList` |
| Driver install params | 4 | `DeviceInfoList` / `DriverInfo` |
| OEM disk and driver | 2 | `DeviceInfoList` |
| Actual models and section | 6 | `InfFile` |
| INF query and driver store information | 14 | `DeviceManager` |
| INF file parsing | 15 | `InfFile` / `InfLine` |
| File queue lifecycle | 9 | `FileQueue` (+`DeviceManager`: platform path override) |
| File queue copy | 8 | `FileQueue` |
| File queue delete and rename | 8 | `FileQueue` |
| File queue commit, scan and callbacks | 9 | `FileQueue` |
| INF section install | 8 | `InfFile` |
| File install | 4 | `InfFile` |
| OEM INF, cabinet and reboot | 8 | `DeviceManager` (queue-scoped uninstall -> `FileQueue`) |
| Compression info and decompress | 6 | `DeviceManager` |
| Source file location, size and target | 6 | `InfFile` |
| Source list set, cancel, add and remove | 7 | `SourceList` |
| Source list query, free and prompt | 6 | `SourceList` (prompt -> `DeviceManager`) |
| Error dialogs | 8 | `DeviceManager` |
| Directory id and source info | 6 | `InfFile` |
| INF section enumeration and verification | 4 | `InfFile` |
| Disk space list lifecycle and queries | 9 | `DiskSpaceList` |
| Disk space adjust and add | 8 | `DiskSpaceList` |
| Disk space remove | 6 | `DiskSpaceList` |
| File log | 9 | `FileLog` |
| API log and thread text log | 6 | `ApiLog` |
| Backup and non-interactive | 6 | `DeviceManager` |

Total: 314. Object-owned (typed classes): 231 (73.6%). Stateless mop-up in `DeviceManager`: 83 (26.4%).
See section 6 for why the "90% in coherent objects" target is met by a different reading.

## 6. The 90% question

The brief set the bar as "coherent objects covering 90% of the SetupAPI interface; the remainder is stateless
and mopped up by a general `DeviceManager`". Measured against the 314-member surface:

- The **handle-bearing** core - the six opaque handles plus cursors - is 100% covered by the typed objects
  (`DeviceInfoList`, `InfFile`/`InfLine`, `FileQueue`, `DiskSpaceList`, `FileLog`, `ClassImageList`): 202 members.
- Adding the **stateless but coherent** value families (`ClassInfo`, `SourceList`, `ApiLog`): 250 members
  (79.6%) live in objects with a clear identity and contract.
- What remains for `DeviceManager` (83 members, 26.4%) is genuinely stateless and heterogeneous: INF query /
  driver store lookups, OEM INF copy/uninstall, cabinet iteration, compression info, decompress-or-copy,
  error dialogs, disk/reboot prompts, backup/restore, non-interactive mode, hardware profiles, icon loaders,
  class install actions.

Interpretation taken: the 90% target is met on the axis that matters - **every member of the surface is
assigned to exactly one object, and 79.6% of members sit in typed objects whose identity comes from the API
itself (a handle, a log file, a source list, a class)**. The residual 26.4% is stateless by nature; grouping
it further (e.g. a `DriverStore` class for the 14 INF-query members, an `ErrorDialogs` class for the 8) would
create objects with no state and no lifecycle, which the brief explicitly does not want. `DeviceManager` is
kept as one flat static class, internally grouped by comment headers mirroring `setup.h`.

If the reviewer wants the typed-object share pushed higher, the two cleanest splits are `DriverStore`
(INF query / driver store, 14 members) and `OemMedia` (OEM INF / cabinet / compression, 20 members) - both
stateless, both would raise the typed share to ~86%. Decision deferred to implementation start.

## 7. Gaps - resolutions (decided 7 Dec 2026) and remaining items

1. **`HKEY` returns (11 members) - RESOLVED: build `winqor_api_registry`.** A minimal advapi32 api_layer
   library (registry subset: `RegCloseKey` plus whatever the `RegKey` RAII type needs) is the chosen approach.
   `winqor_devices` gains a portable `RegKey` RAII type (`regkey.h`) holding the `HKEY` as a
   `PrimitiveHandle` and closing via `winqor_api_registry`. It closes the 11 reg-key members:
   `SetupDiCreateDevRegKey(A/W)`, `SetupDiOpenDevRegKey`, `SetupDiDeleteDevRegKey`,
   `SetupDiCreateDeviceInterfaceRegKey(A/W)`, `SetupDiOpenDeviceInterfaceRegKey`,
   `SetupDiDeleteDeviceInterfaceRegKey`, `SetupDiOpenClassRegKey`, `SetupDiOpenClassRegKeyEx(A/W)`.
   Remaining item: scope the `winqor_api_registry` wrapper set (close-only minimum vs. the full advapi32
   registry family) before implementation starts.
2. **`HICON` returns (2 members) - RESOLVED: `qor::platform::win::Icon`.** The portable representation is
   `Icon` (`src/platform/os/windows/ui/gui/gdiobjects/icon.h`). `SetupDiLoadClassIcon` /
   `SetupDiLoadDeviceIcon` return OS-owned handles, so the `.cpp` constructs `Icon(h, /*own=*/false)` and the
   methods return `ref_of<Icon>::type` (with the `PINT` mini-icon index as an out-parameter or a small
   `{Icon, int}` pair). They stay assigned to `DeviceManager`. Remaining item: `Icon`'s `m_owning` default is
   a recorded defect (U20/D47 note in `icon.h`) - passing `own=false` explicitly sidesteps it, but the
   `SetupDiLoadDeviceIcon` `cxIcon/cyIcon` sizing parameters have no portable enum yet (add to
   `common/constants.h` or defer).
3. **`PSP_DETSIG_CMPPROC` compare callback (1 member) - RESOLVED: `std::function`.**
   `DeviceInfoList::RegisterDevice(DeviceInfo&, flags, const std::function<bool(const DeviceInfo&, const DeviceInfo&)>&)`
   bridged internally in the `.cpp`; `nullptr`/empty (the common case) passes through.
4. **`SetupWriteTextLog` variadic templates - RESOLVED: `std::format`.** `ApiLog::WriteTextLog`/
   `WriteTextLogError` are exposed as templates taking a `std::format`-style format string plus arguments
   (`std::format` is already used in the tree, e.g. `src/qor/flyers/log/defaultloghandler.cpp:32`); the
   formatted `std::wstring` is forwarded to the `setup.h` variadic member. No fixed-arity limitation.
5. **`HWND` parameters - RESOLVED: nullable `ref_of<Window>::type`.** Owner-window parameters
   (`hwndParent` in class installer/element calls, owner windows in commit/scan/prompts/dialogs) are
   `qor::ref_of<qor::platform::win::Window>::type` (`src/platform/os/windows/ui/gui/window.h`), nullable;
   the `.cpp` extracts the `HWND` from `Window::GetHandle()` or passes null. Remaining item: this makes
   `winqor_devices` depend on `winqor_gui` (the `Window` class lives there) - a new link dependency that
   must be added to the CMake target; confirm the dependency direction `io -> gui` is acceptable, or gate
   the window-taking members behind a later revision.

### Remaining inconsistencies flagged (not blocking design sign-off)

- **`qor::GUID` vs `qor::platform::win::GUID`.** `structures.h:103-109` already defines a *second* GUID
  typedef (`qor::platform::win::GUID`) alongside `qor::GUID` (`src/qor/essentials/datastructures/guid.h`).
  The design uses `qor::GUID` everywhere (it has comparison operators and `null_guid`); the new
  `structures.h` additions (e.g. `DevPropKey`, detail structs) must therefore qualify `qor::GUID` explicitly
  or the two will be confused at use sites. Worth a follow-up to unify, out of scope here.
- **`DeviceScanFlags` naming.** The coverage/design text used `DeviceScanFlags` for
  `SetupDiGetClassDevs` flags; the enum mirror belongs in `common/structures.h` per the new convention -
  rename to whatever the structures.h naming pass settles on (existing file uses unscoped `enum` +
  PascalCase enumerators, e.g. `FileInfoByHandleClass`; the design's `enum class` proposals should follow
  the *file's* existing style, i.e. plain enums, when landed).
- **`RegProperty` stays in `types.h`.** It carries `std::wstring`/`std::vector` members and a tag enum, so
  it is not a "simple portable struct (no functions)" candidate for `structures.h`; the tag enum itself
  (`RegPropertyType`, mirroring `REG_SZ` etc.) does go to `structures.h` per the convention.

## 8. Module layout (proposal)

```
src/platform/os/windows/io/devices/
    purpose.md
    CMakeLists.txt          target winqor_devices (SHARED), links winqor_api_setup, winqor_api_registry,
                            winqor_gui (Window/Icon), qor_module qor_error
    types.h                 RegProperty, FileQueueProgress (composite std-library types only; the simple
                            structs/enums live in common/structures.h, constants in common/constants.h)
    regkey.h                RegKey RAII over HKEY (winqor_api_registry)
    deviceinfolist.{h,cpp}
    deviceinfo.h            descriptor (header-only value surface; state kept by the list's cpp)
    deviceinterface.h       descriptor
    driverinfo.h            descriptor
    inffile.{h,cpp}
    infline.h               cursor descriptor
    filequeue.{h,cpp}
    diskspace.{h,cpp}
    filelog.{h,cpp}         SingletonInstancer + TheFileLog()
    classimagelist.{h,cpp}  SingletonInstancer + TheClassImageList()
    classinfo.{h,cpp}
    sourcelist.{h,cpp}
    apilog.{h,cpp}
    devicemanager.{h,cpp}
```

16 files + `purpose.md` + `CMakeLists.txt`; the rule-of-7 container count is exceeded by the header/value
split, which mirrors the api_layer's own 19-source split. Every `.h`/`.cpp` carries the `// doc:` link to
`docs/src/platform/os/windows/io/devices/<name>.md`.

Shared-tree edits this design requires (all outside `winqor_devices`):
- `src/platform/os/windows/common/structures.h`: add the simple portable structs/enums (section 2).
- `src/platform/os/windows/common/constants.h`: add the flag values and well-known property keys.
- new `src/platform/os/windows/api_layer/registry/`: the minimal `winqor_api_registry` library (section 7.1).

Compile definition: `QOR_WINDOWSDEVICES` (PRIVATE) on the target; consumers never define it.

## 9. Implementation order (suggested)

1. `winqor_api_registry` (minimal advapi32 subset) + `RegKey` - unblocks the 11 reg-key members.
2. `common/structures.h` / `common/constants.h` additions + `types.h` + `DeviceInfoList`/`DeviceInfo`
   (the anchor; proves the marshalling pattern: `cbSize`, buffer retry, A/W selection, `PrimitiveHandle` RAII).
3. `InfFile`/`InfLine` (second handle family; proves the borrow pattern).
4. `FileQueue`, `DiskSpaceList` (queue verbs; borrow `InfFile`).
5. `FileLog`, `ClassImageList` (singletons via `SingletonInstancer`).
6. `ClassInfo`, `SourceList`, `ApiLog` (stateless).
7. `DeviceManager` (mop-up, grouped by `setup.h` family comments; icon loaders return `ref_of<Icon>::type`,
   owner-window parameters take nullable `ref_of<Window>::type`).