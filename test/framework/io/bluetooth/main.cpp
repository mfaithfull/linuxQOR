// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/framework/io/bluetooth/deviceservice.h"
#include "src/framework/io/bluetooth/types.h"
#include "src/platform/os/windows/io/bluetooth/winqor_deviceservice.h"

qor_pp_module_requires(ICurrentThread);
qor_pp_module_requires(IBluetoothDeviceService);

using namespace qor::io::bluetooth;

//Device and radio names are wide; this demo's console output is narrow, so names are
//reduced to ASCII. Bluetooth radio/device names here are effectively always ASCII.
static std::string ToNarrow(const std::wstring& w)
{
    std::string out;
    out.reserve(w.size());
    for (wchar_t ch : w)
    {
        out.push_back(ch < 128 ? static_cast<char>(ch) : '?');
    }
    return out;
}

static void PrintDeviceInfo(const BluetoothDeviceInfo& d)
{
    std::cout << "address=0x" << std::hex << d.address << std::dec
              << " class=" << d.classOfDevice
              << " connected=" << (d.isConnected ? "yes" : "no")
              << " paired=" << (d.isPaired ? "yes" : "no")
              << " remembered=" << (d.isRemembered ? "yes" : "no")
              << " name='" << ToNarrow(d.name) << "'\n";
}

static void PrintRadioInfo(const BluetoothRadioInfo& r)
{
    std::cout << "address=0x" << std::hex << r.address << std::dec
              << " class=" << r.classOfDevice
              << " manufacturer=0x" << std::hex << r.manufacturer << std::dec
              << " name='" << ToNarrow(r.name) << "'\n";
}

//Well-known services are Bluetooth Base UUID service classes, so Data1 carries the 16-bit class code.
static void PrintServiceInfo(const BluetoothServiceInfo& s)
{
    std::cout << "device=0x" << std::hex << s.deviceAddress
              << " service=0x" << s.serviceId.Data1
              << std::dec << " name='" << ToNarrow(s.name) << "'\n";
}

static void PrintLocalServiceInfo(const BluetoothLocalServiceInfo& s)
{
    std::cout << "service=0x" << std::hex << s.serviceId.Data1
              << std::dec << " instance=" << s.instance
              << " name='" << ToNarrow(s.name) << "'"
              << " device='" << ToNarrow(s.deviceString) << "'"
              << " enabled=" << (s.enabled ? "yes" : "no") << "\n";
}

int main(int argc, char** argv)
{
    std::cout.setf(std::ios_base::unitbuf);

    //Default observation window is one minute so a real Bluetooth device can be toggled
    //on and off; an optional first argument overrides it (seconds) for quick runs.
    int durationSeconds = 90;
    if (argc > 1)
    {
        int requested = std::atoi(argv[1]);
        if (requested > 0)
        {
            durationSeconds = requested;
        }
    }

    std::cout << "QORTestBthDeviceService\n";
    std::cout << "DeviceService receiver slots connected; observing for " << durationSeconds << "s.\n";
    std::cout << "Toggle a Bluetooth radio or device on/off to see it arrive and leave.\n\n";

    try
    {
        DeviceService service;

        service.Receiver().deviceDiscovered.Connect([](const BluetoothDeviceInfo& d)
        {
            std::cout << "[deviceDiscovered] ";
            PrintDeviceInfo(d);
        });
        service.Receiver().deviceUpdated.Connect([](const BluetoothDeviceInfo& d)
        {
            std::cout << "[deviceUpdated] ";
            PrintDeviceInfo(d);
        });
        service.Receiver().deviceLost.Connect([](const BluetoothDeviceInfo& d)
        {
            std::cout << "[deviceLost] ";
            PrintDeviceInfo(d);
        });
        service.Receiver().serviceDiscovered.Connect([](const BluetoothServiceInfo& s)
        {
            std::cout << "[serviceDiscovered] ";
            PrintServiceInfo(s);
        });
        service.Receiver().serviceLost.Connect([](const BluetoothServiceInfo& s)
        {
            std::cout << "[serviceLost] ";
            PrintServiceInfo(s);
        });
        service.Receiver().localServiceRegistered.Connect([](const BluetoothLocalServiceInfo& s)
        {
            std::cout << "[localServiceRegistered] ";
            PrintLocalServiceInfo(s);
        });
        service.Receiver().localServiceUnregistered.Connect([](const BluetoothLocalServiceInfo& s)
        {
            std::cout << "[localServiceUnregistered] ";
            PrintLocalServiceInfo(s);
        });
        service.Receiver().radioDiscovered.Connect([](const BluetoothRadioInfo& r)
        {
            std::cout << "[radioDiscovered] ";
            PrintRadioInfo(r);
        });
        service.Receiver().serviceError.Connect([](const qor::ErrorBase& e)
        {
            std::cout << "[serviceError] " << e.what().Content() << "\n";
        });

        service.Setup();
        std::cout << "DeviceService started; the initial enumeration follows, then live changes.\n";

        std::this_thread::sleep_for(std::chrono::seconds(durationSeconds));

        service.Shutdown();
        std::cout << "\nDeviceService stopped cleanly.\n";
        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}

qor::Module& ThisModule(void)
{
    static qor::Module QORModule("Querysoft Open Runtime: Test Bluetooth Device Service Module", qor_pp_module_ver_string);
    return QORModule;
}