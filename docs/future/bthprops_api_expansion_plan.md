# winqor_api_bthprops API Expansion Plan

## Objective

Extend `winqor_api_bthprops` from 5 functions (radio enumeration only) to cover the entire `bthprops.cpl` API surface (~60 functions), enabling category 3 Bluetooth device discovery and management.

## Current State

**Implemented (5 functions in radio.h/radio.cpp):**
- BluetoothFindFirstRadio
- BluetoothFindNextRadio
- BluetoothFindRadioClose
- BluetoothGetRadioInfo
- BluetoothIsConnectable

## Target State

**Complete bthprops.cpl coverage (~60 functions) organized by functional area:**

### 1. Radio Management (existing - radio.h/radio.cpp)
Already implemented:
- BluetoothFindFirstRadio / BluetoothFindNextRadio / BluetoothFindRadioClose
- BluetoothGetRadioInfo
- BluetoothIsConnectable

### 2. Device Discovery & Enumeration (discovery.h/discovery.cpp) - PRIORITY
**Essential for category 3 support:**
- BluetoothFindFirstDevice / BluetoothFindNextDevice / BluetoothFindDeviceClose
- BluetoothGetDeviceInfo
- BluetoothIsDiscoverable
- BluetoothEnableDiscovery
- BluetoothEnableIncomingConnections

### 3. Device Management (management.h/management.cpp)
- BluetoothDisconnectDevice
- BluetoothRemoveDevice
- BluetoothUpdateDeviceRecord
- BluetoothDisplayDeviceProperties

### 4. Authentication & Pairing (authentication.h/authentication.cpp)
- BluetoothAuthenticateDevice / BluetoothAuthenticateDeviceEx
- BluetoothAuthenticateMultipleDevices
- BluetoothRegisterForAuthentication / BluetoothRegisterForAuthenticationEx
- BluetoothUnregisterAuthentication
- BluetoothSendAuthenticationResponse / BluetoothSendAuthenticationResponseEx
- BluetoothAuthenticationAgent

### 5. Service Discovery (SDP) (service.h/service.cpp)
- BluetoothSdpEnumAttributes
- BluetoothSdpGetAttributeValue
- BluetoothSdpGetContainerElementData
- BluetoothSdpGetElementData
- BluetoothSdpGetString
- BluetoothEnumerateInstalledServices

### 6. Service Management (servicemgmt.h/servicemgmt.cpp)
- BluetoothSetLocalServiceInfo
- BluetoothSetServiceState

### 7. Device Selection UI (selection.h/selection.cpp)
- BluetoothSelectDevices / BluetoothSelectDevicesFree

### 8. Advanced Enumeration (advanced.h/advanced.cpp)
**Browse groups:**
- BluetoothFindFirstBrowseGroup / BluetoothFindNextBrowseGroup / BluetoothFindBrowseGroupClose

**Class IDs:**
- BluetoothFindFirstClassId / BluetoothFindNextClassId / BluetoothFindClassIdClose

**Profile descriptors:**
- BluetoothFindFirstProfileDescriptor / BluetoothFindNextProfileDescriptor / BluetoothFindProfileDescriptorClose

**Protocol descriptors:**
- BluetoothFindFirstProtocolDescriptorStack / BluetoothFindNextProtocolDescriptorStack / BluetoothFindProtocolDescriptorStackClose
- BluetoothFindFirstProtocolEntry / BluetoothFindNextProtocolEntry / BluetoothFindProtocolEntryClose

**Services:**
- BluetoothFindFirstService / BluetoothFindFirstServiceEx / BluetoothFindNextService / BluetoothFindServiceClose

### 9. Utility Functions (utility.h/utility.cpp)
- BluetoothIsVersionAvailable
- BluetoothMapClassOfDeviceToIconPath
- BluetoothMapClassOfDeviceToString

### 10. Excluded (COM/Applet functions)
- CPlApplet
- DllCanUnloadNow
- DllGetClassObject

## Implementation Strategy

### Phase 1: Device Discovery (Priority - enables category 3)
1. Create `discovery.h` with device enumeration functions
2. Create `discovery.cpp` with implementations
3. Compile-verify against SDK headers
4. Test basic device enumeration

### Phase 2: Device Management
1. Create `management.h` with device control functions
2. Create `management.cpp` with implementations
3. Compile-verify

### Phase 3: Authentication & Pairing
1. Create `authentication.h` with pairing functions
2. Create `authentication.cpp` with implementations
3. Compile-verify

### Phase 4: Service Discovery (SDP)
1. Create `service.h` with SDP functions
2. Create `service.cpp` with implementations
3. Compile-verify

### Phase 5: Service Management & Selection
1. Create `servicemgmt.h` and `selection.h`
2. Create corresponding .cpp files
3. Compile-verify

### Phase 6: Advanced Enumeration
1. Create `advanced.h` with browse/class/profile/protocol enumeration
2. Create `advanced.cpp` with implementations
3. Compile-verify

### Phase 7: Utility Functions
1. Create `utility.h` with version and COD mapping functions
2. Create `utility.cpp` with implementations
3. Compile-verify

## Implementation Patterns

**Follow existing radio.h/radio.cpp patterns:**
- Use `qor_pp_useswinapi(bthprops.cpl, FunctionName)` for runtime binding
- Use `Library::Call` for function invocation
- Use `Win32ErrorHandler` for exception handling
- Return value checking:
  - Raw pass-through for enumeration handles (NULL = end of enumeration)
  - `BoolCheck` for BOOL returns
  - `TSuccessCheck<DWORD>` for DWORD returns where 0 = success
  - `CheckReturn<HRESULT>::TType` for HRESULT returns

**Namespace structure:**
```cpp
namespace qor { namespace win { namespace api { namespace BthProps {
  // Function declarations
}}}} // qor::win::api::BthProps
```

**Critical: Namespace closing braces**
- Each namespace opening must have exactly one closing brace
- Use comment markers: `}}}} // qor::win::api::BthProps`
- Verify brace count matches namespace depth (4 levels = 4 closing braces)

## File Organization

```
src/platform/os/windows/api_layer/bthprops/
  radio.h / radio.cpp          (existing - radio enumeration)
  discovery.h / discovery.cpp  (new - device discovery)
  management.h / management.cpp (new - device management)
  authentication.h / authentication.cpp (new - pairing)
  service.h / service.cpp      (new - SDP)
  servicemgmt.h / servicemgmt.cpp (new - service management)
  selection.h / selection.cpp  (new - device selection UI)
  advanced.h / advanced.cpp    (new - advanced enumeration)
  utility.h / utility.cpp      (new - utility functions)
  winqor_api_bthprops.cpp      (existing - module bootstrap)
  CMakeLists.txt               (update to add new source files)
  purpose.md                   (update to document all functions)
```

## Verification Strategy

**Incremental build verification after each phase:**
1. Add new .h/.cpp files to CMakeLists.txt
2. Build target: `cmake --build cmakebuild --target winqor_api_bthprops --config Debug`
3. Verify zero errors and warnings
4. Check exports: `dumpbin /exports winqor_api_bthprops.dll`
5. Confirm all functions are exported with correct signatures

**Test approach:**
- Create minimal test program that calls each function category
- Verify functions can be loaded via GetProcAddress
- Test basic enumeration flows where possible

## Success Criteria

1. All ~60 bthprops.cpl functions wrapped
2. Zero build errors/warnings
3. All functions exported correctly
4. Functions can be called at runtime (GetProcAddress succeeds)
5. Documentation complete in purpose.md

## Timeline Estimate

- Phase 1 (Discovery): ~2-3 hours
- Phase 2-7 (remaining): ~1-2 hours per phase
- Total: ~10-15 hours of implementation time

## Risks & Mitigations

**Risk:** Some functions may have complex parameter structures or callbacks
**Mitigation:** Wrap parameters as void* or use portable types, document SDK types in comments

**Risk:** Namespace brace errors (observed in recent files)
**Mitigation:** Explicit verification of brace counts after each file creation

**Risk:** Some functions may be obsolete or not available on all Windows versions
**Mitigation:** Document availability requirements, use conditional compilation if needed