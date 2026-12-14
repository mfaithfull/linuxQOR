# Bluetooth Device Service Design (qor_bthdeviceservice)

## Overview

The `qor_bthdeviceservice` is a QOR Feature that provides a background service for Bluetooth device discovery and management. It runs in its own thread, owns the device enumeration interface, and communicates with other threads via signals/slots.

**Location:** `src/framework/io/bluetooth/`  
**Namespace:** `qor::io::bluetooth`  
**Module define:** `QOR_BTHDEVICESERVICE` (for the portable interface)  
**Implementation module:** `winqor_bluetooth` (Windows-specific implementation)

## Architecture

### QOR Feature Pattern

Following the `LogAggregator` pattern from `src/components/qor/logaggregator/`:

```cpp
namespace qor { namespace io { namespace bluetooth {

    class qor_pp_module_interface(QOR_BTHDEVICESERVICE) DeviceService : public app::IFeature
    {
    public:
        typedef ref_of<DeviceService>::type ref;
        
        DeviceService();
        virtual ~DeviceService() noexcept;
        
        virtual void Setup();
        virtual void Shutdown();
        
        // Interface for receiving commands and events
        DeviceServiceReceiver& Receiver();
        
    private:
        ref_of<thread::ThreadPool>::type m_threadPool;
        DeviceServiceReceiver m_receiver;
    };

}}} // qor::io::bluetooth
```

### Component Structure

```
src/framework/io/bluetooth/
  CMakeLists.txt
  qor_bthdeviceservice.cpp        # Module bootstrap
  deviceservice.h                 # DeviceService Feature class
  deviceservice.cpp               # DeviceService implementation
  deviceservicereceiver.h         # Signal receiver for commands
  deviceservicereceiver.cpp       # Receiver implementation
  purpose.md
  
src/platform/os/windows/io/bluetooth/
  winqor_bluetooth.cpp            # Update to register implementation
  winqor_deviceservice.h          # Windows implementation class
  winqor_deviceservice.cpp        # Windows implementation
```

### Portable Interface

The `IBluetoothDeviceService` interface defines the contract:

```cpp
namespace qor { namespace io { namespace bluetooth {

    class IBluetoothDeviceService
    {
    public:
        virtual ~IBluetoothDeviceService() = default;
        
        // Device discovery
        virtual std::vector<BluetoothRadioInfo> EnumerateRadios() = 0;
        virtual std::vector<BluetoothDeviceInfo> EnumerateDevices() = 0;
        
        // Device discovery control
        virtual bool StartDiscovery(unsigned long radioHandle, unsigned long duration) = 0;
        virtual bool StopDiscovery(unsigned long radioHandle) = 0;
        virtual bool IsDiscoveryActive(unsigned long radioHandle) = 0;
        
        // Radio management
        virtual bool EnableDiscovery(unsigned long radioHandle, bool enabled) = 0;
        virtual bool EnableIncomingConnections(unsigned long radioHandle, bool enabled) = 0;
        
        // Device information
        virtual BluetoothDeviceInfo GetDeviceInfo(BluetoothAddress address) = 0;
        virtual bool IsDeviceConnectable(BluetoothAddress address) = 0;
        
    };

}}} // qor::io::bluetooth
```

### Signal Receiver Pattern

Following the `LogReceiver` pattern from `src/components/qor/logaggregator/logreceiver.h`:

```cpp
namespace qor { namespace io { namespace bluetooth {

    class qor_pp_module_interface(QOR_BTHDEVICESERVICE) DeviceServiceReceiver : public SlotBase
    {
    public:
        DeviceServiceReceiver();
        virtual ~DeviceServiceReceiver() noexcept;
        
        void Stop();
        
        // Signal emission points
        Signal<BluetoothRadioInfo> radioDiscovered;
        Signal<BluetoothDeviceInfo> deviceDiscovered;
        Signal<BluetoothDeviceInfo> deviceLost;
        Signal<qor::error> serviceError;
        
    private:
        virtual void queueSlot(PendingSlot data, ConnectionKind type) override;
        virtual bool compareThreads() const override;
        
        std::deque<PendingSlot> m_array;
        std::mutex m_mutex;
        std::condition_variable m_alarm;
        bool m_running;
    };

}}} // qor::io::bluetooth
```

### Windows Implementation

The Windows-specific implementation in `winqor_bluetooth`:

```cpp
namespace qor { namespace io { namespace win { namespace bluetooth {

    class qor_pp_module_interface(QOR_WINDOWSBLUETOOTH) WindowsDeviceService : public io::bluetooth::IBluetoothDeviceService
    {
    public:
        WindowsDeviceService();
        virtual ~WindowsDeviceService();
        
        virtual std::vector<io::bluetooth::BluetoothRadioInfo> EnumerateRadios() override;
        virtual std::vector<io::bluetooth::BluetoothDeviceInfo> EnumerateDevices() override;
        
        virtual bool StartDiscovery(unsigned long radioHandle, unsigned long duration) override;
        virtual bool StopDiscovery(unsigned long radioHandle) override;
        virtual bool IsDiscoveryActive(unsigned long radioHandle) override;
        
        virtual bool EnableDiscovery(unsigned long radioHandle, bool enabled) override;
        virtual bool EnableIncomingConnections(unsigned long radioHandle, bool enabled) override;
        
        virtual io::bluetooth::BluetoothDeviceInfo GetDeviceInfo(io::bluetooth::BluetoothAddress address) override;
        virtual bool IsDeviceConnectable(io::bluetooth::BluetoothAddress address) override;
        
    private:
        // Windows-specific handles and state
        HBLUETOOTH_RADIO_FIND m_radioFindHandle;
        HBLUETOOTH_DEVICE_FIND m_deviceFindHandle;
        
    };

}}} // qor::io::win::bluetooth
```

### Registration Pattern

Following the socket registration pattern from `src/platform/os/windows/io/network/winqor_sockets.cpp`:

```cpp
// In winqor_bluetooth.cpp
qor::Module& ThisModule(void)
{
    static qor::Module QORModule("Querysoft Open Runtime: Windows Bluetooth Module", qor_pp_module_ver_string);
    
    // Register the Windows-specific implementation
    static qor::TypeRegEntry<qor::io::win::bluetooth::WindowsDeviceService, qor::io::bluetooth::IBluetoothDeviceService> regDeviceService;
    
    return QORModule;
}
```

## Thread Management

### Background Thread Loop

The `DeviceService` Feature runs a background thread that:

1. **Initialization** (`Setup()`):
   - Create thread pool
   - Start background thread
   - Initialize Windows Bluetooth APIs
   - Register for device change notifications

2. **Main Loop**:
   ```cpp
   while (m_running) {
       // Process pending commands from signal queue
       ProcessCommandQueue();
       
       // Check for device changes
       CheckDeviceChanges();
       
       // Emit signals for discovered devices
       EmitDiscoverySignals();
       
       // Sleep briefly to avoid busy-waiting
       std::this_thread::sleep_for(std::chrono::milliseconds(100));
   }
   ```

3. **Shutdown** (`Shutdown()`):
   - Set `m_running = false`
   - Wait for thread to complete
   - Clean up Windows handles
   - Shutdown thread pool

### Command Processing

Commands from other threads are sent via signals to the `DeviceServiceReceiver`:

```cpp
// From any thread
service.Receiver().commandSignal(StartDiscoveryCommand(radioHandle, duration));

// In the background thread
void DeviceService::ProcessCommandQueue()
{
    while (!m_commandQueue.empty()) {
        auto command = m_commandQueue.front();
        m_commandQueue.pop();
        
        switch (command.type) {
            case StartDiscovery:
                m_impl->StartDiscovery(command.radioHandle, command.duration);
                break;
            case StopDiscovery:
                m_impl->StopDiscovery(command.radioHandle);
                break;
            // ... other commands
        }
    }
}
```

## Data Types

### Bluetooth Address

```cpp
namespace qor { namespace io { namespace bluetooth {
    
    using BluetoothAddress = unsigned __int64;
    
    class BluetoothAddressClass
    {
    public:
        static bool IsMajorClass(BluetoothAddress address, unsigned long majorClass);
        static bool IsMinorClass(BluetoothAddress address, unsigned long majorClass, unsigned long minorClass);
    };

}}} // qor::io::bluetooth
```

### Radio Information

```cpp
namespace qor { namespace io { namespace bluetooth {
    
    struct BluetoothRadioInfo
    {
        BluetoothAddress address;
        std::wstring name;
        unsigned long class;
        unsigned short manufacturer;
        // Additional fields from BLUETOOTH_RADIO_INFO
    };

}}} // qor::io::bluetooth
```

### Device Information

```cpp
namespace qor { namespace io { namespace bluetooth {
    
    struct BluetoothDeviceInfo
    {
        BluetoothAddress address;
        std::wstring name;
        unsigned long classOfDevice;
        bool isConnected;
        bool isPaired;
        // Additional fields from BLUETOOTH_DEVICE_INFO
    };

}}} // qor::io::bluetooth
```

## Module Dependencies

### qor_bthdeviceservice (Portable Feature)

**CMakeLists.txt dependencies:**
- `qor_module` - QOR core
- `qor_error` - Error handling
- `qor_thread` - ThreadPool for background thread
- `qor_signals` - Signal/Slot communication
- `qor_framework` - IFeature base class

### winqor_bluetooth (Windows Implementation)

**CMakeLists.txt dependencies:**
- `qor_module` - QOR core
- `qor_error` - Error handling
- `winqor_common` - PrimitiveHandle
- `winqor_devices` - Device interface enumeration
- `winqor_api_bthprops` - Bluetooth API bindings
- `qor_bthdeviceservice` - Portable interface

## Implementation Phases

### Phase 1: Portable Interface and Feature Setup
1. Create `src/framework/io/bluetooth/` directory
2. Create `deviceservice.h` with `DeviceService` Feature class
3. Create `deviceservicereceiver.h` with signal receiver
4. Create `qor_bthdeviceservice.cpp` module bootstrap
5. Create `CMakeLists.txt`
6. Create `purpose.md`

### Phase 2: Background Thread Implementation
1. Implement `DeviceService::Setup()` and `Shutdown()`
2. Implement background thread loop
3. Implement command queue processing
4. Add thread safety mechanisms

### Phase 3: Windows Implementation
1. Create `winqor_deviceservice.h` and `winqor_deviceservice.cpp`
2. Implement `IBluetoothDeviceService` interface
3. Implement radio enumeration using `winqor_api_bthprops`
4. Implement device enumeration
5. Implement discovery control

### Phase 4: Integration and Registration
1. Update `winqor_bluetooth.cpp` to register implementation
2. Add `TypeRegEntry` for `WindowsDeviceService`
3. Test integration with existing bluetooth module

### Phase 5: Signal Emission
1. Implement signal emission for discovered devices
2. Implement signal emission for device changes
3. Add notification handling for WM_DEVICECHANGE

## Critical Implementation Notes

### Namespace Closing Braces

**CRITICAL:** Every namespace opening must have exactly matching closing braces.

For `namespace qor { namespace io { namespace bluetooth {`:
```cpp
}}} // qor::io::bluetooth
```

For `namespace qor { namespace io { namespace win { namespace bluetooth {`:
```cpp
}}}} // qor::io::win::bluetooth
```

**Verify brace count in every file before compiling.**

### Thread Safety

- The `DeviceServiceReceiver` must be thread-safe for signal emission
- Use mutex/condition_variable for command queue
- Ensure Windows API calls are made from the correct thread (the background thread)

### Resource Cleanup

- Close all Windows handles in `Shutdown()`
- Ensure thread pool is properly shut down
- Clean up signal connections

## Testing Strategy

1. **Unit tests** for portable interface
2. **Integration tests** for Windows implementation
3. **Thread safety tests** for concurrent access
4. **Signal emission tests** for event notification

## Success Criteria

1. `DeviceService` Feature starts and stops cleanly
2. Background thread runs without busy-waiting
3. Windows implementation enumerates radios and devices
4. Signals are emitted for discovered devices
5. No resource leaks or handle leaks
6. Thread-safe operation verified

## References

- Feature pattern: `src/components/qor/logaggregator/logaggregator.h`
- Signal receiver: `src/components/qor/logaggregator/logreceiver.h`
- Socket registration: `src/platform/os/windows/io/network/winqor_sockets.cpp`
- ThreadPool: `src/framework/parallel/thread/threadpool.h`
- IFeature base: `src/framework/app/role/ifeature.h`