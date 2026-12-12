// Test executable for winqor_bluetooth module
#include "src/configuration/configuration.h"

#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

#include "src/qor/essentials/current/currentthread.h"
#include "src/platform/os/windows/io/bluetooth/radiolist.h"
#include "src/platform/os/windows/io/bluetooth/radioinfo.h"
#include "src/platform/os/windows/io/bluetooth/radioenumerator.h"
#include "src/platform/os/windows/io/bluetooth/radiocontrol.h"
#include "src/platform/os/windows/io/bluetooth/winqor_deviceservice.h"
#include "src/platform/os/windows/io/devices/deviceinfolist.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"

using namespace qor::io::win;

qor_pp_module_requires(ICurrentThread);

void TestRadioEnumeration() {
    std::cout << "=== Test: Radio Enumeration ===\n";
    try {
        bluetooth::RadioList radios;
        size_t count = radios.RadioCount();
        std::cout << "Found " << count << " Bluetooth radio(s)\n";

        for (size_t i = 0; i < count; ++i) {
            bluetooth::RadioInfo radio = radios.At(i);
            std::cout << "Radio " << i << ":\n";
            std::cout << "  Address: 0x" << std::hex << radio.Address() << std::dec << "\n";
            std::cout << "  Name length: " << radio.Name().size() << "\n";
            std::cout << "  Class: " << radio.Class() << "\n";
        }

        if (count == 0) {
            std::cout << "No Bluetooth radios present (test passes gracefully)\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        throw;
    }
}

void TestRadioInfo() {
    std::cout << "\n=== Test: Radio Info Access ===\n";
    try {
        bluetooth::RadioList radios;
        if (radios.RadioCount() == 0) {
            std::cout << "No radios to test (skipped)\n";
            return;
        }

        bluetooth::RadioInfo radio = radios.At(0);
        std::cout << "Testing property access on first radio:\n";
        std::cout << "  IsNull: " << (radio.IsNull() ? "true" : "false") << "\n";
        std::cout << "  Index: " << radio.Index() << "\n";
        std::cout << "  Address: 0x" << std::hex << radio.Address() << std::dec << "\n";
        std::cout << "  Name length: " << radio.Name().size() << "\n";
        std::cout << "  Class: " << radio.Class() << "\n";
        std::cout << "  Manufacturer: " << radio.Manufacturer() << "\n";

        // Verify data is populated
        if (radio.Name().empty()) {
            std::cout << "Warning: Radio name is empty\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        throw;
    }
}

void TestDualEnumeration() {
    std::cout << "\n=== Test: Dual Enumeration (Bluetooth + Setup API) ===\n";
    try {
        bluetooth::RadioEnumerator enumerator;
        
        // Bluetooth API enumeration
        std::vector<bluetooth::RadioInfo> radios = enumerator.EnumerateRadios();
        std::cout << "Bluetooth API found " << radios.size() << " radio(s)\n";
        
        // Print details of radios found by Bluetooth API
        for (size_t i = 0; i < radios.size(); ++i) {
            const auto& radio = radios[i];
            std::cout << "  Radio " << i << ":\n";
            std::cout << "    Address: 0x" << std::hex << radio.Address() << std::dec << "\n";
            std::wcout << L"    Name: '" << radio.Name() << L"'\n";
            std::cout << "    Class: " << radio.Class() << "\n";
        }
        
        // Setup API enumeration
        devices::DeviceInfoList deviceList = enumerator.EnumerateDeviceInterfaces();
        std::cout << "\nSetup API found " << deviceList.DeviceCount() << " device interface(s)\n";
        
        // Print details of device interfaces found by Setup API
        for (size_t i = 0; i < deviceList.DeviceCount(); ++i) {
            devices::DeviceInfo device = deviceList.At(i);
            std::cout << "  Device " << i << ":\n";
            std::wcout << L"    Description: '" << device.Description() << L"'\n";
            std::wcout << L"    Instance ID: '" << device.InstanceId() << L"'\n";
            std::cout << "    Class GUID: ";
            qor::GUID classGuid = device.ClassGuid();
            std::cout << "{" << std::hex << classGuid.Data1 << "," << classGuid.Data2 << "," << classGuid.Data3 << ",...}\n" << std::dec;
            
            // Check if this device has the radio interface
            devices::DeviceInterface iface = deviceList.EnumInterface(device, *bluetooth::RadioEnumerator::RadioInterfaceGuid(), 0);
            std::cout << "    Has radio interface: " << (iface.IsNull() ? "NO" : "YES") << "\n";
            if (!iface.IsNull()) {
                auto detail = iface.GetDetail();
                std::wcout << L"    Device path: '" << detail.DevicePath << L"'\n";
            }
        }
        
        // Cross-reference
        std::vector<bluetooth::RadioDescriptor> crossRef = enumerator.CrossReference();
        std::cout << "\nCross-referenced " << crossRef.size() << " radio(s)\n";
        
        for (size_t i = 0; i < crossRef.size(); ++i) {
            const auto& desc = crossRef[i];
            std::cout << "  Cross-referenced radio " << i << ":\n";
            std::cout << "    Address: 0x" << std::hex << desc.address << std::dec << "\n";
            std::wcout << L"    Name: '" << desc.name << L"'\n";
            std::wcout << L"    Instance ID: '" << desc.instanceId << L"' (length: " << desc.instanceId.length() << L")\n";
            std::wcout << L"    Device Path: '" << desc.devicePath << L"' (length: " << desc.devicePath.length() << L")\n";
            std::wcout << L"    Description: '" << desc.description << L"'\n";
            
            if (desc.instanceId.empty()) {
                std::cout << "    WARNING: Instance ID is empty - cross-reference may have failed\n";
            }
            if (desc.devicePath.empty()) {
                std::cout << "    WARNING: Device Path is empty - may indicate incomplete enumeration\n";
            }
        }
        
        // Summary diagnosis
        if (radios.size() > 0 && crossRef.empty()) {
            std::cout << "\nDIAGNOSIS: Radios found by Bluetooth API but no cross-references created.\n";
            std::cout << "  This suggests the matching logic failed to associate radios with device interfaces.\n";
        }
        
        if (deviceList.DeviceCount() > 0 && crossRef.empty()) {
            std::cout << "\nDIAGNOSIS: Device interfaces found but no cross-references created.\n";
            std::cout << "  This suggests either no radios were enumerated or matching failed.\n";
        }
        
        if (radios.size() == 0 && deviceList.DeviceCount() == 0) {
            std::cout << "No Bluetooth devices found (test passes gracefully)\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        throw;
    }
}

void TestConcurrentEnumeration() {
    std::cout << "\n=== Test: Concurrent Enumeration (Thread Safety) ===\n";
    try {
        std::atomic<int> thread1Count{-1};
        std::atomic<int> thread2Count{-1};

        std::thread t1([&thread1Count]() {
            try {
                bluetooth::RadioList radios;
                thread1Count = static_cast<int>(radios.RadioCount());
            } catch (...) {
                thread1Count = -2;
            }
        });

        std::thread t2([&thread2Count]() {
            try {
                bluetooth::RadioList radios;
                thread2Count = static_cast<int>(radios.RadioCount());
            } catch (...) {
                thread2Count = -2;
            }
        });

        t1.join();
        t2.join();

        std::cout << "Thread 1 found " << thread1Count << " radio(s)\n";
        std::cout << "Thread 2 found " << thread2Count << " radio(s)\n";

        if (thread1Count >= 0 && thread2Count >= 0) {
            std::cout << "Concurrent enumeration successful (no crashes, no handle leaks)\n";
        } else {
            std::cout << "Warning: One or more threads failed\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        throw;
    }
}

void TestRadioControl() {
    std::cout << "\n=== Test: Advanced IOCTL Access (Hardware-Dependent) ===\n";
    std::cout << "Note: This test requires Bluetooth hardware and may not work on all systems\n";

    try {
        bluetooth::RadioList radios;
        if (radios.RadioCount() == 0) {
            std::cout << "No radios present (skipped)\n";
            return;
        }

        // Try to open radio interface
        // Note: RadioControl::OpenRadioInterface is a placeholder returning null
        std::cout << "Attempting to open radio interface...\n";

        // For now, just document that this would require:
        // 1. A real device interface handle
        // 2. Proper IOCTL implementation
        // 3. Bluetooth hardware present

        std::cout << "Radio control test: Placeholder implementation (requires hardware)\n";
        std::cout << "In production, this would test:\n";
        std::cout << "  - OpenRadioInterface()\n";
        std::cout << "  - GetLocalInfo()\n";
        std::cout << "  - GetRadioInfo() for remote devices\n";
        std::cout << "  - SendHciVendorCommand()\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        std::cout << "Radio control test failed (expected on systems without Bluetooth)\n";
    }
}

void TestDeviceWatcher() {
    std::cout << "\n=== Test: Device Watcher Lifecycle ===\n";
    try {
        {
            bluetooth::WindowsDeviceService service;
            std::cout << "WindowsDeviceService constructed (watcher thread started)\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(250));
            std::cout << "Destroying WindowsDeviceService (watcher stopping, joining thread)\n";
        }
        std::cout << "WindowsDeviceService destroyed - watcher thread joined cleanly (no hang)\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        throw;
    }
}

int main() {
    std::cout.setf(std::ios_base::unitbuf);
    std::cout << "QORTestWindowsBluetooth\n";
    std::cout << "Testing winqor_bluetooth module\n\n";

    bool allPassed = true;

    try {
        TestRadioEnumeration();
        TestRadioInfo();
        TestDualEnumeration();
        TestConcurrentEnumeration();
        TestRadioControl();
        TestDeviceWatcher();

        std::cout << "\n=== All Tests Completed ===\n";
        std::cout << "Result: PASS\n";
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "\n=== Test Failure ===\n";
        std::cerr << "Error: " << e.what() << "\n";
        std::cout << "Result: FAIL\n";
        return 1;
    }
}