---
Type: WikiPage
PageType: module
Title: "qor_bthdeviceservice"
Target: qor_bthdeviceservice
Status: current
LastVerified: 2026-12-22
Claims: 11
Summary: "The portable Bluetooth device service feature: a header-only IBluetoothDeviceService contract of fifteen virtuals that platform implementations register against without linking, a DeviceService feature whose alarm-driven background loop diffs device/radio/service snapshots and tracks local-service registration, a nine-signal SlotBase receiver, and two in-tree consumers - the QORTestBthDeviceService app and the obexserver example."
Anchors:
  - { kind: in-tree, path: src/framework/io/bluetooth/CMakeLists.txt, symbol: qor_bthdeviceservice, verified: 2026-12-10 }
  - { kind: in-tree, path: src/framework/io/bluetooth/CMakeLists.txt, anchor: commit:8874c16166d6894465bdeb198787498124db9665, verified: 2026-12-10 }
  - { kind: in-tree, path: src/framework/io/bluetooth/CMakeLists.txt, anchor: commit:f279e151faf7a79c816a18d84394c3743d37d683, verified: 2026-12-13 }
  - { kind: in-tree, path: src/framework/io/CMakeLists.txt, symbol: add_subdirectory, verified: 2026-12-12 }
  - { kind: in-tree, path: src/framework/io/bluetooth/ibluetoothdeviceservice.h, symbol: IBluetoothDeviceService, verified: 2026-12-14 }
  - { kind: in-tree, path: src/framework/io/bluetooth/deviceservice.h, symbol: DeviceService, verified: 2026-12-14 }
  - { kind: in-tree, path: src/framework/io/bluetooth/deviceservicereceiver.h, symbol: DeviceServiceReceiver, verified: 2026-12-14 }
  - { kind: in-tree, path: src/framework/io/bluetooth/types.h, symbol: DeviceServiceCommand, verified: 2026-12-14 }
  - { kind: in-tree, path: src/framework/io/bluetooth/qor_bthdeviceservice.cpp, symbol: ThisModule, verified: 2026-12-14 }
  - { kind: in-tree, path: src/platform/os/windows/io/bluetooth/winqor_deviceservice.h, symbol: WindowsDeviceService, verified: 2026-12-14 }
Sources:
  - hook-8874c16166-qor_bthdeviceservice
  - hook-f279e151fa-qor_bthdeviceservice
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
- The contract is header-only: `IBluetoothDeviceService` (`ibluetoothdeviceservice.h:20`) carries
  fifteen virtuals with empty-body defaults - enumeration (`EnumerateRadios` `:27`, `EnumerateDevices`
  `:28`, `EnumerateServices` `:32`), local-service registration (`RegisterLocalService` `:36`,
  `UnregisterLocalService` `:37`, `EnumerateLocalServices` `:38`), discovery control (`StartDiscovery`
  `:41`, `StopDiscovery` `:42`, `IsDiscoveryActive` `:43`, `EnableDiscovery` `:46`,
  `EnableIncomingConnections` `:47`, `EnableOperationAsServer` `:48`), information (`GetDeviceInfo`
  `:51`, `IsDeviceConnectable` `:52`) and the change callback (`SetDeviceChangeCallback` `:59`) - and
  its destructor is defaulted inline (`:24`), so no exported symbol is required and implementations
  need not link the dll (`:16-19`). `IBluetoothDeviceServiceGUID` is declared through
  `qor_pp_declare_guid_of`.
- The seam is platform-side: `WindowsDeviceService`
  (`src/platform/os/windows/io/bluetooth/winqor_deviceservice.h:32`) implements the contract over
  bthprops.cpl in `winqor_bluetooth` - stateless, every enumeration opens its own session - and runs a
  `DeviceWatcher` thread from its constructor: a hidden `winqor_gui` window registered for
  `WM_DEVICECHANGE` device-interface notifications with `DEVICE_NOTIFY_ALL_INTERFACE_CLASSES` and no
  interface filter (`winqor_deviceservice.cpp:299-311`, comment `:118-127`), pumped by a `winqor_gui`
  `MessageHandler` (`DeviceWatcherMessageHandler` `:194-214`, 100 ms loop timeout `:320`); the
  destructor stops the watcher and joins the thread (`winqor_deviceservice.h:18-31`).
- `DeviceService` (`deviceservice.h:28`) is an `app::IFeature` feature marked `QOR_BTHDEVICESERVICE`:
  `Setup()` (`deviceservice.cpp:24-47`) sets the running flag, constructs the implementation through
  the factory seam `deviceservice.h:81` declares, registers `OnDeviceChangeNotification` as its
  device-change callback (`:30-39`) and starts the background thread; `Shutdown()` (`:49-67`) clears
  the flag, stops the receiver (`:53`) and wakes the background thread through its alarm (`:55-56`).
- The background loop (`deviceservice.cpp:69-87`) is alarm-driven, not a poll: it waits on
  `m_changeAlarm` with a 100 ms fallback timeout (`:81-85`) and runs `CheckDeviceChanges()` on each
  wake - a device-interface broadcast raises the callback (`OnDeviceChangeNotification` `:308-315`),
  which sets `m_changePending` and notifies. `ProcessCommandQueue` (`:89-93`) is an empty placeholder -
  its comment names "Phase 3" - so the command queue is enqueued but never drained.
  `CheckDeviceChanges` (`:95-176`) fires `serviceError` when the implementation is null, otherwise
  enumerates devices, radios and services, diffs them against the previous snapshots by address, fires
  the discovery and local-service signals, and turns a caught `std::exception` into `serviceError`.
- The local-service half is live: `RegisterLocalService` (`deviceservice.cpp:239-265`),
  `UnregisterLocalService` (`:269-294`) and `EnumerateLocalServices` (`:297-306`) forward to the
  implementation and keep `m_localServices` (`deviceservice.h:71`) in step; `SyncServices` (`:183-221`)
  and `RetireServices` (`:224-235`) drive the diff, and `EnableOperationAsServer` (`:322-325`) forwards
  to the implementation.
- `DeviceServiceReceiver` (`deviceservicereceiver.h:67`) is a `SlotBase`: `queueSlot` pushes a
  `PendingSlot` and notifies (`deviceservicereceiver.cpp:51-56`) and `compareThreads` returns false
  (`:58-61`), so slots fire on the calling thread. Its nine `Signal<T>` members (`:80-88`) -
  `radioDiscovered`, `deviceDiscovered`, `deviceUpdated`, `deviceLost`, `serviceDiscovered`,
  `serviceLost`, `localServiceRegistered`, `localServiceUnregistered`, `serviceError` - ride a local
  `Signal` template (`:23-65`) of mutex-guarded `std::function` slots with `Connect`/`DisconnectAll`/
  `Count`. `EnqueueCommand`/`DequeueCommand` (`deviceservicereceiver.cpp:30-49`) front a
  `std::queue<DeviceServiceCommand>` with its own mutex and alarm; `DequeueCommand` is non-blocking.
- The types are plain structs (`types.h`): `BluetoothAddress = std::uint64_t` (`:15`),
  `BluetoothRadioInfo` (`:17-23`), `BluetoothDeviceInfo {address, name, classOfDevice, isConnected,
  isPaired, isRemembered}` (`:25-33`, `isRemembered` `:32`), `BluetoothServiceInfo` (`:51-56`),
  `BluetoothLocalServiceInfo` (`:68-75`), an `operator==` for each (`:38-46`, `:58-63`, `:77-84`), the
  `CommandType` enum (`:86-94`) and `DeviceServiceCommand` (`:96-103`).
- The Windows implementation fills `isRemembered` from the device info's remembered flag
  (`winqor_deviceservice.cpp:392`), names services through `WellKnownServiceNames` (`:85-116`, used by
  `EnumerateServices` `:407-444`), and grants itself the `SE_LOAD_DRIVER_NAME` privilege via the
  `winqor_api_adv` leaf for `EnableOperationAsServer` (`:471-491`); its `EnumerateLocalServices` returns
  an empty list (`:581-587`).
- Bootstrap: `ThisModule` (`qor_bthdeviceservice.cpp:17-23`) returns the Module "Querysoft Open Runtime:
  Bluetooth Device Service Module" and registers `TypeRegEntry<DeviceService, DeviceService>` (`:21`).
- Two in-tree consumers now link the dll: `QORTestBthDeviceService`
  (`test/framework/io/bluetooth/CMakeLists.txt:16` links `qor_module qor_error qor_bthdeviceservice
  winqor_bluetooth winqor_thread qor_current`, added under WIN32 at `test/CMakeLists.txt:151`) and the
  obexserver example (`examples/advanced/obexserver/CMakeLists.txt:17` links `qor_netserver qor_obex
  qor_bthdeviceservice`; `obexadvertise.cpp:31` calls `RegisterLocalService` and `:42` unregisters).
  The platform test app `QORTestWindowsBluetooth`
  (`test/platform/os/windows/io/bluetooth/CMakeLists.txt:18`) still links `winqor_bluetooth` and its
  winqor dependencies instead - consistent with the header-only contract.

## Failure modes

- The command queue is write-only: `EnqueueCommand` pushes and notifies, but `ProcessCommandQueue` is an
  empty placeholder (`deviceservice.cpp:89-93`), so a queued `StartDiscovery`/`StopDiscovery` command is
  never executed - the discovery-control half of the interface is inert through the service, and only
  the alarm-driven enumeration does work.
- The watcher accepts every device interface: `DEVICE_NOTIFY_ALL_INTERFACE_CLASSES` with no filter
  (`winqor_deviceservice.cpp:299-311`) means a USB or storage device change wakes the background loop
  and runs a full Bluetooth enumeration, not just a Bluetooth change - correct but wasteful, and the
  work is proportional to unrelated device churn.

## See also

[[qor_module]] [[qor_error]] [[qor_thread]] [[qor_signals]] [[qor_role]] [[qor_current]] [[qor_obex]]