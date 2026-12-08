---
Session: ses_da9ec7b6affeG7pJaqvX8qjnki
Prompt: 'Please implement the next item of the plan at docs\future\ImplementWinqorDevices\plan.md'
#A list of files to read after compacting
Resources:
  - docs/future/ImplementWinqorDevices/plan.md (root, Cursor 1)
  - docs/future/ImplementWinqorDevices/VocabAndDeviceInfoList/plan.md (Cursor 1)
  - docs/future/ImplementWinqorDevices/VocabAndDeviceInfoList/PortableStructsAndEnums/plan.md (Cursor 5, done)
  - docs/future/ImplementWinqorDevices/VocabAndDeviceInfoList/PropertyKeysAndIconSizes/plan.md (next)
  - src/platform/os/windows/common/structures.h (vocabulary landed, uncommitted)
  - src/platform/os/windows/io/devices/regkey.cpp (dtor/move Detach fix, uncommitted)
  - src/platform/os/windows/api_layer/{setup,registry}/winqor_api_*.cpp + CMakeLists.txt (DLL load fix)
  - test/devices/{test_main,test_regkey}.cpp (issue handler + test fixes)
  - docs/agent/decisions/D152.md D153.md D157.md D163.md
#Write the session plan here to ensure it survives compacting
#Check off items as they are completed so they don't have to be rechecked
#Trust the plan
---

Plan:

  - [x] Implement next plan item = root item 2 -> VocabAndDeviceInfoList item 1 -> PortableStructsAndEnums (5 Atomic items, all edits to structures.h)
  - [x] All 5 items executed: 4 length constants, 8 structs, 15 enums, 3 install-params mirrors
  - [x] Verify: cl /Zs syntax check + sizeof/offsetof static asserts vs SDK + winqor_common + winqor_console + winqor_devices + QORTestDevices builds
  - [x] Regenerate cmakebuild (QOR.sln lacked winqor_devices -> MSB1009)
  - [x] Bump plan cursors: PortableStructsAndEnums 5, VocabAndDeviceInfoList 1, root 1; rewrite Resume sections
  - [x] Clean tmp/_tmp_* scratch files from this session
  - [x] Fix QORTestDevices (user follow-up): exit 3 -> 4/4 green, EXITCODE=0
  - [x] Root-caused exit 3: RegKey dtor closed handle without Detach() -> PrimitiveHandle dtor warning ->
        no IssueHandler on stack -> escalate warning->continuable->serious -> throw during unwind -> terminate
  - [x] regkey.cpp: Detach() before RegCloseKey in ~RegKey() and operator=(RegKey&&)
  - [x] test_main.cpp: TestIssueHandler : IssueHandler<ErrorBase> prints [ISSUE] to stderr, returns true
  - [x] test_regkey.cpp: Detach() the 0x1234 sentinel; live test opens nullptr class key (USB class not
        installed on this machine); all [DIAG] instrumentation removed
  - [x] setup/registry CMakeLists: add setupapi / advapi32 to link line; explicit ::LoadLibrary in both
        api_layer TUs (linker strips an import lib with no referenced symbol)
  - [ ] Report to user: QORTestDevices green; pre-existing QOROpTests/qor_property link break; commit question

Findings that survive compacting:

  - "winqor_common builds clean" is a vacuous gate for structures.h - none of its three TUs includes the
    header. Real gates: standalone cl /Zs TU, sizeof/offsetof static asserts vs SDK, winqor_console.
  - Enumerator prefixes resolved at build time (D152 §1 families): RegPropertyType fully Reg*;
    DeviceInterfaceFlags -> Interface* (SPINT_DEFAULT collided with DIGCF_DEFAULT); Create*/Open*/Copy*/
    QueueScan*/FileLog* + FindDups + NoAdd.
  - ERROR-ESCALATION HAZARD: any CheckReturn-checked API whose failure raises while another exception is
    unwinding becomes std::terminate (exit 3). Always install an IssueHandler<ErrorBase> in test mains, and
    never let a RAII dtor call a checked close on a handle it did not open.
  - qor_pp_useswinapi resolves through Kernel32::GetModuleHandle, so the system DLL must already be loaded.
    Linking setupapi/advapi32 is necessary but NOT sufficient - dumpbin /dependents shows neither import
    because the linker strips an import lib nothing references. Explicit ::LoadLibrary is required.
  - GUID_DEVCLASS_USB ({a5dcbf10-...}) is not installed on this dev machine; SetupDiOpenClassRegKey only
    succeeds for NULL / GUID_DEVCLASS_NET / GUID_DEVCLASS_SYSTEM. Tests assert shape, not device presence (D151).
  - PRE-EXISTING, UNRELATED: QOROpTests fails LNK1104 'qor_property.lib'. src/qor/property has no
    CMakeLists.txt (deleted in 9c801ab7, an ancestor of HEAD) yet test/operational/CMakeLists.txt:22,31 and
    8 examples still link qor_property. Not caused by this session's edits.
  - cmakebuild must be regenerated after any CMakeLists.txt change.