---
Type: WikiPage
PageType: module
Title: "qor_bthdeviceservice"
Target: qor_bthdeviceservice
Status: current
LastVerified: 2026-12-12
Claims: 11
Summary: "The portable Bluetooth device service feature: a header-only IBluetoothDeviceService contract that platform implementations register against without linking, a DeviceService feature polling discovery on a 100 ms thread, and a SlotBase receiver emitting radio/device signals - the dll itself has no in-tree consumer."
Anchors:
  - { kind: in-tree, path: src/framework/io/bluetooth/CMakeLists.txt, symbol: qor_bthdeviceservice, verified: 2026-12-10 }
  - { kind: in-tree, path: src/framework/io/bluetooth/CMakeLists.txt, anchor: commit:8874c16166d6894465bdeb198787498124db9665, verified: 2026-12-10 }
  - { kind: in-tree, path: src/framework/io/CMakeLists.txt, symbol: add_subdirectory, verified: 2026-12-12 }
  - { kind: in-tree, path: src/framework/io/bluetooth/ibluetoothdeviceservice.h, symbol: IBluetoothDeviceService, verified: 2026-12-12 }
  - { kind: in-tree, path: src/framework/io/bluetooth/deviceservice.h, symbol: DeviceService, verified: 2026-12-12 }
  - { kind: in-tree, path: src/framework/io/bluetooth/deviceservicereceiver.h, symbol: DeviceServiceReceiver, verified: 2026-12-12 }
  - { kind: in-tree, path: src/framework/io/bluetooth/types.h, symbol: DeviceServiceCommand, verified: 2026-12-12 }
  - { kind: in-tree, path: src/framework/io/bluetooth/qor_bthdeviceservice.cpp, symbol: ThisModule, verified: 2026-12-12 }
  - { kind: in-tree, path: src/platform/os/windows/io/bluetooth/winqor_deviceservice.h, symbol: WindowsDeviceService, verified: 2026-12-12 }
Sources:
  - hook-8874c16166-qor_bthdeviceservice
Judges:
  - cmake --build cmakebuild --target qor_bthdeviceservice --parallel 8
  - cmakebuild/src/framework/io/bluetooth/Debug/qor_bthdeviceservice.dll
---

# qor_bthdeviceservice

The folder's own `purpose.md` states the design the code keeps: a portable Bluetooth device service
feature for `qor::io::bluetooth` in which `DeviceService` owns the discovery thread,
`DeviceServiceReceiver` queues commands and emits radio and device discovery signals, and platform
implementations register against the interface.

- The library declaration is a 14-line `CMakeLists.txt`: `set(target qor_bthdeviceservice)` (`:2`),
  `add_library(${target} SHARED qor_bthdeviceservice.cpp deviceservice.cpp
  deviceservicereceiver.cpp)` (`:4`) - three TUs - stamping `QOR_BTHDEVICESERVICE` PRIVATE (`:9`) and
  linking `qor_module qor_error qor_thread qor_signals qor_role` (`:14`). It is configured:
  `src/framework/io/CMakeLists.txt:2` adds `bluetooth`, and the dll is built under
  `cmakebuild/src/framework/io/bluetooth/Debug/`.
- The contract is header-only: `IBluetoothDeviceService` (`ibluetoothdeviceservice.h:19`) carries nine
  virtuals with empty-body defaults - `EnumerateRadios`/`EnumerateDevices` return `{}` (`:26-27`), the
  discovery-control and information methods return `false` or `{}` (`:30-40`) - and its destructor is
  defaulted inline (`:23`), so no exported symbol is required and implementations need not link the dll
  (`:15-18`). `IBluetoothDeviceServiceGUID` (`:47`) is declared through `qor_pp_declare_guid_of`.
- The seam is platform-side: `WindowsDeviceService`
  (`src/platform/os/windows/io/bluetooth/winqor_deviceservice.h:30`) implements the contract over
  bthprops.cpl in `winqor_bluetooth` - stateless, every enumeration opens its own session - and runs a
  `DeviceWatcher` thread from its constructor: a hidden `winqor_gui` window registered for
  `WM_DEVICECHANGE` device-interface notifications filtered to the Bluetooth radio interface GUID,
  pumped by a `winqor_gui` `MessageHandler`; the destructor stops the watcher and joins the thread
  (`:16-29`).
- `DeviceService` (`deviceservice.h:24`) is an `app::IFeature` feature marked `QOR_BTHDEVICESERVICE`:
  `Setup()` (`deviceservice.cpp:23-35`) sets the running flag, constructs the implementation through
  `ExternalFactory<IBluetoothDeviceService>::Construct()` (`:27`) - the factory seam `deviceservice.h:60`
  declares - starts a `ThreadPool(1)` and a background `std::thread`; `Shutdown()` (`:37-52`) stops the
  receiver, joins the thread and shuts the pool down.
- The background loop (`deviceservice.cpp:54-64`) polls every 100 ms: `ProcessCommandQueue()` then
  `CheckDeviceChanges()`. `ProcessCommandQueue` (`:66-70`) is an empty placeholder - its comment names
  "Phase 3" - so the command queue is enqueued but never drained. `CheckDeviceChanges` (`:72-145`) fires
  `serviceError` when the implementation is null (`:74-78`), otherwise enumerates devices and radios,
  diffs them against the previous snapshot by address and fires `deviceDiscovered`/`deviceLost`/
  `radioDiscovered`, turning a caught `std::exception` into `serviceError` (`:141-144`).
- `DeviceServiceReceiver` (`deviceservicereceiver.h:67`) is a `SlotBase`: `queueSlot` pushes a
  `PendingSlot` and notifies (`deviceservicereceiver.cpp:51-56`) and `compareThreads` returns false
  (`:58-61`), so slots fire on the calling thread. Its four `Signal<T>` members - `radioDiscovered`,
  `deviceDiscovered`, `deviceLost`, `serviceError` (`deviceservicereceiver.h:80-83`) - ride a local
  `Signal` template (`:23-65`) of mutex-guarded `std::function` slots with `Connect`/`DisconnectAll`/
  `Count`. `EnqueueCommand`/`DequeueCommand` (`deviceservicereceiver.cpp:30-49`) front a
  `std::queue<DeviceServiceCommand>` with its own mutex and alarm; `DequeueCommand` is non-blocking.
- The types are plain structs (`types.h`): `BluetoothAddress = std::uint64_t` (`:13`),
  `BluetoothRadioInfo {address, name, classOfDevice, manufacturer}` (`:15-21`), `BluetoothDeviceInfo
  {address, name, classOfDevice, isConnected, isPaired}` (`:23-30`), and the `CommandType` enum
  (`:32-40`) with `DeviceServiceCommand {type, address, radioHandle, duration, enabled}` (`:42-49`).
- Bootstrap: `ThisModule` (`qor_bthdeviceservice.cpp:17-23`) returns the Module "Querysoft Open Runtime:
  Bluetooth Device Service Module" and registers `TypeRegEntry<DeviceService, DeviceService>` (`:21`).
- Nothing in the tree links the dll: the only `CMakeLists.txt` naming `qor_bthdeviceservice` is its own,
  and the `QORTestWindowsBluetooth` app
  (`test/platform/os/windows/io/bluetooth/CMakeLists.txt:18`) links `winqor_bluetooth` and its winqor
  dependencies instead - consistent with the header-only contract. The built artifact exists:
  `cmakebuild/src/framework/io/bluetooth/Debug/qor_bthdeviceservice.dll` stamped 2026-12-10.

## Failure modes

- The command queue is write-only: `EnqueueCommand` pushes and notifies, but `ProcessCommandQueue` is an
  empty placeholder (`deviceservice.cpp:66-70`), so a queued `StartDiscovery`/`StopDiscovery` command is
  never executed - the discovery-control half of the interface is inert through the service, and only
  the 100 ms enumeration poll does work.
- The dll's compiled surface has no in-tree consumer: nothing links `qor_bthdeviceservice`, so a break
  in `deviceservice.cpp` or `deviceservicereceiver.cpp` is caught only by this lib's own build, while
  the contract header is consumed by `winqor_bluetooth` without linking - an interface change
  recompiles the platform leaf but proves nothing about the feature.

## See also

[[qor_module]] [[qor_error]] [[qor_thread]] [[qor_signals]] [[qor_role]]