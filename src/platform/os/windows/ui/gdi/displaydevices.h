// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gdi/displaydevices.md

#ifndef QOR_PP_H_WINDOWS_GDI_DISPLAYDEVICES
#define QOR_PP_H_WINDOWS_GDI_DISPLAYDEVICES

#include <string>

#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/common/handles/handle.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINGDI) DisplayDevices
    {
        DisplayDevices() = default;
        virtual ~DisplayDevices() = default;

        unsigned int Enumerate(bool(fDisplay)(DisplayDevice&));
        unsigned int EnumerateDisplaySettings(const TCHAR* deviceName, bool(fMode)(DeviceMode&));
        long ChangeSettings(const TCHAR* lpszDeviceName, DeviceMode* deviceMode, unsigned long flags, void* param);
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GDI_DISPLAYDEVICES
