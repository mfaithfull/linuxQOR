# winqor_devices - implementation review

Review date 9 Dec 2026. Subject: `src/platform/os/windows/io/devices` (namespace `qor::io::win::devices`,
target `winqor_devices`) against `docs/future/winqor_devicesDesign.md` (design dated 7 Dec 2026) and the
workspace conventions in `memory-bank/codingConventions.md` / `docs/skills/QORconventions.md`.

Scope of this review: reading of every header and `.cpp` in the module, the shared-tree additions it required
(`common/structures.h`, `common/constants.h`, the new `api_layer/registry`), the test folder `test/devices`,
and the CMake wiring. A member-by-member audit of all 314 `SetupApi` members against `setup.h` was **not**
performed here; the coverage statement below is based on the design's own family table and on spot-checks of
the families that carry the design's resolutions.

## 1. Verdict

The module is a faithful, well-structured implementation of the design. The portable-header rule holds
everywhere (no system or `winqor_api*` header appears in any `winqor_devices` header; SDK types never cross
the boundary; handles are held as `PrimitiveHandle`). The object model, the singleton mechanics, the
`std::format` writers, the nullable `Window` owner parameters and the `Icon(h, own=false)` loaders all match
the design's resolutions (section 7). The design's own fallback - splitting the stateless mop-up into
`DriverStore`, `OemMedia` and a slimmer `DeviceManager` - was taken, which is exactly what design section 6
proposed.

It is **not fully complete**. Three classes of gap exist, detailed in section 3:

1. **Declared-but-undefined public methods.** `DriverInfo` declares five value accessors and `DeviceInfo`
   declares three (`Description`, `GetInstallParams`, `SetInstallParams`) that have no definition anywhere in
   the tree. The design (section 4.2) and the existing `driverinfo.md` both promise them.
2. **One design resolution is missing.** The `RegisterDevice` duplicate-detection comparison callback
   (design section 7.3, `std::function<bool(const DeviceInfo&, const DeviceInfo&)>`) is not exposed.
3. **Convention drift** in comments, a couple of raw `new`/`delete` sites, and include hygiene - section 4.

None of these is architectural; all are closable without disturbing the design.

## 2. Design conformance

### 2.1 What matches the design

| Design element | Status |
|---|---|
| Portable-header rule (section 1) | Held in every header; SDK/api_layer includes confined to `.cpp` with the "Windows headers last" comment. |
| `PrimitiveHandle` RAII for `HDEVINFO`/`HINF`/`HSPFILEQ`/`HDSKSPC`/`HSPFILELOG` (section 3) | Implemented; move-only containers with `Detach()`, `operator bool`, `IsNull`, `ptr`/`pptr`. |
| Portable vocabulary placement (section 2) | `DevPropKey`, `RegPropertyType`, the flag/detail enums and the detail structs live in `common/structures.h`; well-known `DEVPKEY_*` keys and `IconSize*` in `common/constants.h`; `RegProperty`/`InfClassInfo`/`FileCompressionInfo`/`InfInformation` in `types.h`. Matches the design's table. |
| `RegProperty` tagged value (section 2) | `RegPropertyType` tag + `text`/`binary`/`numeric` payloads in `types.h`. |
| `FileQueueProgress` as `std::function` (section 2) | `typedef std::function<bool(unsigned, const std::wstring&)>`, bridged to `PSP_FILE_CALLBACK_W` by a file-local thunk. |
| `RegKey` RAII over `HKEY` via `winqor_api_registry` (section 7.1) | `regkey.h`/`regkey.cpp`; the new `api_layer/registry` wraps the close-only minimum (`RegCloseKey`, D148) with the `LSTATUS`/`TSuccessCheck` correction (D163). |
| `Icon` / `Window` portable parameters (sections 7.2, 7.5) | Owner-window parameters are nullable `ref_of<Window>::type`; icon loaders construct `Icon(PrimitiveHandle(h), /*own=*/false)` and return `ref_of<Icon>::type`. |
| `std::format` writers for `ApiLog` (section 7.4) | `WriteTextLog`/`WriteTextLogError` are format templates whose bodies never name `SetupApi`; they forward through a non-template "formatted-writer hop" defined in `apilog.cpp`. This is a clean way to keep the SDK type out of the template body. |
| `FileLog` / `ClassImageList` singletons (sections 4.7, 4.8) | `SingletonInstancer` + `TheFileLog()` / `TheClassImageList()`, following the `Platform` precedent. `FileLog` adds a documented hybrid `Initialize`/`Shutdown` (D160 section 1). |
| Stateless `SourceList` / `ApiLog` / `ClassInfo` (sections 4.9-4.11) | Implemented; `SourceList::Query` folds Query+Free into one RAII-in-cpp call; `ClassInfo` folds the machine-qualified `Ex` variants into a trailing optional `machineName`. |
| A/W collapse to wide-only (section 2) | Consistent: the public surface is wide-only; the `.cpp` selects the `W` export or the AW-bound member. |
| Mop-up split (section 6 fallback) | `DriverStore` (INF query / driver store), `OemMedia` (OEM INF / cabinet / reboot / compression), `DeviceManager` (hardware profile, icons, dialogs, disk prompt, class install, platform path, backup/non-interactive). This is the split design section 6 named as the cleanest option. |
| Coverage family assignments | The family-to-object mapping in the design's section 5 table is followed, with the install actions on `DeviceManager` and the reg keys returning `RegKey`. |

### 2.2 Deliberate, documented deviations (acceptable)

- **`InfFile` construction.** The design proposed `static InfFile Open(...)`; the implementation provides a
  constructor `InfFile(fileName, infClass, style, owner)` plus `Open`/`OpenMaster`/`Append` instance methods.
  Functionally equivalent; the constructor form is arguably more QOR-idiomatic. The design's `int* errorLine`
  became `unsigned long*` (portable).
- **`InfLine` holds the context by value.** The design (section 4.4) said the native context is kept inside the
  `InfFile`'s `.cpp`; the implementation stores an `InfContext` **by value** in `InfLine` and copies it field by
  field. The header documents why (the SDK mutates contexts in place; three consumers pass the context by
  pointer). This is a reasonable, documented choice, though it differs from the design's ownership picture.
- **`DiskSpaceOperation` is a `Reserved = 0` placeholder.** `Add`/`Remove` take `unsigned operation`
  (D152 section 3). The enum exists in `structures.h` but is not used at the boundary.
- **`FileLog::LogFile` renamed to `WriteLog`; `ApiLog::Open/Close` renamed to `OpenLog/CloseLog`.** Naming only;
  the renamed forms are clearer against the SDK verbs.
- **`FindByInstanceId` enumerates and compares** rather than going through `SetupDiOpenDeviceInfo` as the design
  suggested. Equivalent outcome; the enumeration form avoids opening a handle that is then discarded.
- **`winqor_gui` dependency committed.** The design flagged the `io -> gui` dependency direction as an open
  question (section 7.5); the implementation committed to it and links `winqor_gui`. Resolved, as the design
  allowed.

### 2.3 Gaps against the design (must close)

See section 3.1 and 3.2.

## 3. Defects and gaps

### 3.1 Declared-but-undefined public methods (highest priority)

`driverinfo.h` declares, and `driverinfo.md` documents, these value accessors - but `driverinfo.cpp` defines
only `GetInstallParams` and `SetInstallParams`:

- `DriverInfo::Provider()`
- `DriverInfo::DriverDate()`
- `DriverInfo::Description()`
- `DriverInfo::ClassGuid()`
- `DriverInfo::GetDetail()`

`deviceinfo.h` declares these - with no definition anywhere in the tree:

- `DeviceInfo::Description()`
- `DeviceInfo::GetInstallParams()`
- `DeviceInfo::SetInstallParams(...)`

Nothing in `src` or `test/devices` references them, so the failure is silent at the call sites that exist - but
the public surface the design (section 4.2) and the doc promise is not callable, and the exported symbols have
no definitions. This is the clearest "design not fully implemented" finding. The natural home for all eight is
the same re-enumerate-then-extract pattern the defined `DriverInfo` install-param methods already use.

### 3.2 Missing design resolution: `RegisterDevice` comparison callback

Design section 7.3 resolved the `PSP_DETSIG_CMPPROC` member as
`RegisterDevice(DeviceInfo&, flags, const std::function<bool(const DeviceInfo&, const DeviceInfo&)>&)`, bridged
internally, with `nullptr`/empty passing through. `deviceinfolist.h` exposes only
`RegisterDevice(DeviceInfo&, DeviceRegisterFlags)` and `deviceinfolist.cpp` passes `nullptr, nullptr, nullptr`
for the compare pair. The `FindDups` flag is exposed but the duplicate-detection callback is not. Close by
adding the overload and bridging the `std::function` through a file-local thunk (the same shape as
`FileProgressThunk`).

### 3.3 Dead portable mirrors in `structures.h`

`DeviceInfoData`, `DeviceInterfaceData` and `DriverInfoData` (added per design section 2) are defined but never
used: the descriptors hold an owning-list pointer plus index pairs and re-enumerate instead of carrying the
native struct. Either adopt these mirrors in the descriptors (which would also address the re-enumeration cost
in 5.2) or remove them. As they stand they are unused public surface.

### 3.4 Raw `new`/`delete` in `classimagelist.cpp`

`ClassImageList`'s constructor and destructor use `new ::SP_CLASSIMAGELIST_DATA()` / `delete`. The conventions
forbid raw `new`/`delete`/`unique_ptr`/`shared_ptr`. The SDK type is deliberately kept out of the header, so
the allocation is opaque - but it should still go through a QOR allocation path (or the struct should be held
by value behind an opaque pointer allocated once). This is the only convention violation of the memory rules in
the module.

### 3.5 `ExpectedBufferLengthHandler` lives in a public header

`deviceinfo.h` declares `ExpectedBufferLengthHandler` (an `IssueHandler` subclass whose `Handle` is defined in
`deviceinfo.cpp`), and six `.cpp` files include `deviceinfo.h` to reach it. It is an internal error-recovery
detail, not part of the public device surface, and it drags `defaulterrorhandler.h` into every includer. Move
it to a module-internal header (or duplicate it per the file-local precedent the module already uses for
`ReadWideString`/`FileProgressThunk`). `deviceinfo.h` also mixes indentation here (4 spaces) against tabs
elsewhere in the same file.

### 3.6 Include hygiene

`deviceinfolist.h` uses `std::vector<unsigned char>` (`GetClassInstallParams`/`SetClassInstallParams`) without
including `<vector>`; it compiles only through transitive includes from `deviceinfo.h`/`deviceinterface.h`.
Add `<vector>` where the type is used.

### 3.7 Fixed-size buffer in `FindByInstanceId`

`FindByInstanceId` reads each instance id into a fixed `wchar_t buffer[256]` with no two-pass retry. An instance
id longer than 255 characters would make `SetupDiGetDeviceInstanceIdW` fail and the device would be silently
skipped. Every other wide-string read in the module uses the probe-then-allocate pattern; this one should too.

### 3.8 `AlternatePlatformInfo` carries fields the SDK shape does not have

The mirror includes the V3-only `ProductType`/`SuiteMask`/`BuildNumber`, but this build does not define
`USE_SP_ALTPLATFORM_INFO_V3`, so the SDK type is the V2 shape and those fields are never marshalled
(`filequeue.cpp`, `driverstore.cpp` both say so). The fields are misleading dead weight in the mirror; either
pin the mirror to the V2 shape or gate the V3 fields behind the same define.

### 3.9 `DeviceInstallParams` holds raw `void*` handles

`DeviceInstallParams` (structures.h) carries `hwndParent`, `InstallMsgHandler`, `InstallMsgHandlerContext` and
`FileQueue` as `void*`. That is a portability leak in a struct that otherwise mirrors the SDK - and its only
consumers (`DeviceInfo::Get/SetInstallParams`) are among the undefined methods in 3.1. When those are
implemented, decide whether these stay `void*` or become portable (`ref_of<Window>::type`, `FileQueue*`).

## 4. Convention compliance

Mostly good. The license header, the `// doc:` link after the license header, the `QOR_WINDOWSDEVICES` PRIVATE
define with a file-static `ThisModule()`, PascalCase verb-first methods, `The*` accessors, `new_ref` for the
icon loaders, and the "configuration.h first / Windows headers last" include order are all followed.

Deviations:

- **Comments longer than two lines.** The conventions say more than two lines belongs in documentation, not in
  a comment. The module is full of 4-7 line block comments (e.g. the `RegKey` destructor rationale, the
  `OpenInterface` index-resolution rationale, the `FileLog`/`ClassImageList` class headers, the `FileProgressThunk`
  rationales). These are currently the only record of the reasoning, which is exactly why the `doc:` tree matters.
  The fix is to move that prose into the `docs/src/.../devices/*.md` contract docs (created alongside this
  review) and trim the in-code comments to one or two lines. This was **not** done to the source in this pass -
  it is a mechanical follow-up.
- **`#endif` and namespace-close comment spacing.** Some files write `#endif//QOR_PP_H_...` and `}}}//ns` (no
  space, matching the convention example); others write `#endif //...` and `}}}} //ns` (with a space). The module
  is internally inconsistent. Pick the no-space form the convention shows.
- **Include-guard prefix.** The new guards are `QOR_PP_H_OS_WINDOWS_IO_DEVICES_*`, omitting the `PLATFORM`
  segment. `common/handles/handle.h` and `common/stringconv.h` use `QOR_PP_H_PLATFORM_OS_WINDOWS_*`, while
  `common/constants.h` and `common/structures.h` omit it - the tree is already split, and the module is at least
  self-consistent with the `constants.h`/`structures.h` half. Worth a tree-wide decision rather than a module
  fix.
- **`qor::platform::win::GUID` still coexists with `qor::GUID`.** The design (section 7) flagged the second
  GUID typedef at `structures.h:105-111` as a confusion risk. The new code consistently uses `qor::GUID` (good),
  but the duplicate typedef remains as a trap for future edits. Out of scope here, as the design said.

## 5. Ease of use and fluency (the reviewer's focus)

### 5.1 Out-parameter style versus value returns

The design consistently proposed **value-returning** readers - `InfLine FindFirstLine(section, key)`,
`std::wstring GetStringField(index)`, `std::vector<std::wstring> EnumSections()`. The implementation delivers
almost all of these as `bool` + out-parameter: `FindFirstLine(section, key, InfLine& line)`,
`GetStringField(line, index, std::wstring& value)`, `EnumSections(std::vector<std::wstring>&)`,
`GetActualModelsSection(line, std::wstring&)`, `GetSourceFileLocation(fileName, unsigned long*, std::wstring&)`,
and the `DeviceManager` dialog/prompt methods. Every call forces the reader to declare a variable, pass it, and
then interpret both the `bool` and the variable. `DiskSpaceList::QueryDrives()`, `SourceList::Query()` and the
`ClassInfo` lookups show the value-returning form works well in this module.

Recommendation: add value-returning overloads (or convert) for the read-side methods - `InfLine` is already a
copyable value type, and `std::wstring`/`std::vector` returns are the established idiom. This is the single
largest fluency improvement available and brings the surface back in line with the design.

### 5.2 Descriptor re-enumeration is O(n) per read

`DeviceInfo`, `DeviceInterface` and `DriverInfo` hold a list pointer plus index pairs, and **every** accessor
re-enumerates from index 0 to the stored index to rebuild the native struct (`ClassGuid`, `InstanceId`,
`GetProperty`, `Provider`, `GetDetail`, the install-param methods, the interface reg-key verbs). For a list with
many devices this makes each property read linear in the device count. The design's stated model was that the
descriptor carries the native struct it was returned with (kept by the list's `.cpp`) - which is precisely what
the unused `DeviceInfoData`/`DeviceInterfaceData`/`DriverInfoData` mirrors (3.3) would support. Either cache the
struct in the descriptor or document the cost; doing both would also retire the dead mirrors.

### 5.3 `void* fileQueue` in the public `InfFile` surface

`InfFile::InstallFilesFromInfSection(..., void* fileQueue, ...)` takes a raw native `HSPFILEQ` in a public
header - the one place the portable boundary is crossed by a caller-supplied handle. `inffile.h` cannot include
`filequeue.h` (it would be circular), but it can forward-declare `class FileQueue;` and take `const FileQueue&`,
with `filequeue.h` included in the `.cpp` to reach `nativeHandle()`. That removes the only raw-handle parameter
from the public install surface. The same applies to `InstallClass`/`GetBackupInformation`/`PrepareQueueForRestore`
- those already take `const FileQueue&` correctly, so `InfFile` is the outlier.

### 5.4 `nativeHandle()` is public on every handle type

`InfFile`, `FileQueue` and `DiskSpaceList` expose `nativeHandle()` (and a public `void*`-taking constructor) in
their portable headers. It is a pragmatic escape hatch for cross-`.cpp` use, but it is raw-handle surface on an
otherwise portable interface. If the goal is "no SDK type crosses the boundary," consider narrowing these to
friends of the consuming classes or an internal header, so the public header stays handle-opaque.

### 5.5 `RegProperty` has no typed accessors

`RegProperty` is a four-field tagged struct (`type` + `text` + `binary` + `numeric`); callers must inspect
`type` before touching the right field, and a `RegMultiSz` decoded into `text` loses its list structure (the
multi-string is stored as one `std::wstring` with embedded NULs). Typed accessors (`std::wstring Text()`,
`std::vector<std::wstring> MultiSz()`, `unsigned long Numeric()`, `std::vector<uint8_t> Binary()`) or a small
visitor would make consumption much cleaner and would fix the `RegMultiSz` round-trip.

### 5.6 Minor

- `DeviceInfoList::CreateDevice`/`OpenDevice`/`GetSelectedDevice` locate the new/opened device by enumerating and
  comparing `DevInst` plus the `ClassGuid` field by field. Correct, but verbose; a `qor::GUID`-vs-`::GUID`
  equality helper (or `std::memcmp` over the whole GUID) would shorten it and remove the repeated
  `reinterpret_cast` GUID-comparison boilerplate that appears throughout the module.
- `FileLog::Shutdown()` is terminal: after it the singleton's handle is null and later `WriteLog`/`Query` calls
  return false/empty, and `TheFileLog()` does not re-open. Document that Shutdown cannot be undone, or allow
  re-initialization.
- The `WideSetupParam` trick (handing `std::wstring` bytes to a `PCSTR`-declared AW-bound member) is clever and
  correct under `qor_pp_unicode`, but it is the kind of subtlety that belongs in a contract doc, not only in a
  code comment.

## 6. Recommended follow-ups, in priority order

**Status 9 Dec 2026:** items 1, 2, 3, 4 and 5 are implemented. Item 3: the `InfFile` read-side out-parameters
became value returns - `FindFirstLine`/`GetLineByIndex` return `InfLine` (with the new `InfLine::IsNull()`
sentinel) and the string/vector readers (`GetStringField`, `GetMultiSzField`, `GetBinaryField`,
`GetActualModelsSection`, `GetLineText`, `GetActualSectionToInstall(Ex)`, `EnumSections`, `GetTargetPath`,
`GetSourceInfo`) return by value, folding failure to empty; `GetSourceFileLocation` returns the path as
`std::wstring` with an optional `unsigned long* sourceId`. `GetIntField`/`GetSourceFileSize` keep `bool` + out
(0 is a legitimate value) and `DeviceManager::CopyError`/`PromptForDisk` keep the D162 section 2 bool + path
shape (two meaningful outputs, neither folds to a sentinel). 5.2 resolved by documenting the O(n)
re-enumeration cost rather than caching - the descriptors always reflect the list's current state; 3.3: the
unused `DeviceInfoData`/`DeviceInterfaceData`/`DriverInfoData` mirrors are removed from `structures.h`.
Item 4: `InfFile::InstallFilesFromInfSection` takes `const FileQueue&`, resolved through the queue's own
`nativeHandle()` accessor; `FileQueue` is forward-declared in `inffile.h` and `filequeue.h` is included in
`inffile.cpp`, so the raw handle no longer crosses the public boundary. Item 5: `ExpectedBufferLengthHandler`
moved out of `deviceinfo.h` into the new module-internal `bufferlengthhandler.h` (defined in `deviceinfo.cpp`,
included by the seven sizing-probe `.cpp` files); `<vector>` added to `deviceinfolist.h`; `FindByInstanceId`
given the two-pass probe-then-allocate read. `winqor_devices` and `QORTestDevices` build; the test suite passes
61/61. Items 6-8 remain open.

1. Define the eight missing methods (3.1) - `DriverInfo::Provider/DriverDate/Description/ClassGuid/GetDetail`
   and `DeviceInfo::Description/GetInstallParams/SetInstallParams` - using the re-enumerate-then-extract pattern
   already present in `driverinfo.cpp`. *(done 9 Dec 2026)*
2. Add the `RegisterDevice` comparison-callback overload (3.2), bridged like `FileProgressThunk`. *(done 9 Dec 2026)*
3. Replace the read-side out-parameters with value returns (5.1), and cache the native struct in the descriptors
   or document the O(n) cost (5.2) - the latter also retires the dead mirrors (3.3). *(done 9 Dec 2026)*
4. Change `InfFile::InstallFilesFromInfSection` to take `const FileQueue&` (5.3). *(done 9 Dec 2026)*
5. Move `ExpectedBufferLengthHandler` out of `deviceinfo.h` (3.5); add the missing `<vector>` include (3.6);
   give `FindByInstanceId` a two-pass read (3.7). *(done 9 Dec 2026)*
6. Replace the raw `new`/`delete` in `classimagelist.cpp` with a QOR allocation path (3.4).
7. Trim the over-long in-code comments into the contract docs (section 4) and settle the `#endif`/namespace-close
   spacing and guard-prefix questions tree-wide.
8. Decide the `AlternatePlatformInfo` V3-field and `DeviceInstallParams` `void*`-handle questions (3.8, 3.9).

## 7. What is genuinely good

- The portable-header discipline is real and consistently enforced, including the subtle "formatted-writer hop"
  that keeps `SetupApi` out of the `ApiLog` template bodies.
- The file-local duplication precedent (`ReadWideString`, `FileProgressThunk`, the DEVPROPKEY/RegProperty
  marshalling helpers) is a deliberate, documented response to the no-shared-SDK-helper-header rule, and it is
  applied consistently.
- The A/W collapse is uniform, and the `WideSetupParam`/`WideOpt`/`MachineNameParam`/`OwnerHandle` helpers keep
  the `.cpp` bodies short.
- The `Ex`-fold pattern (trailing optional `machineName`, optional interface-class GUID) removes a large amount
  of SDK surface duplication without losing the machine-qualified capability.
- The handle containers are uniform and correct in their RAII shape (`Detach`-then-close, null folding,
  `operator bool`/`IsNull`), and the `RegKey` destructor comment correctly reasons about the exception-during-
  unwind hazard.
- The test folder mirrors the source area and exercises the live-legal reads (list enumeration, interfaces,
  reg keys, INF parsing, source list, API log) with the proposition-chained assertions the conventions require.