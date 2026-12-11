// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/devicechange.md

#include "src/configuration/configuration.h"

#include "devicechange.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool DeviceChangeHandler::ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(Window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmDeviceChange:
                {
                    lResult = OnDeviceChange(Window, wParam, lParam);
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    long long DeviceChangeHandler::OnDeviceChange(Window& Window, unsigned long long wParam, long long lParam)
    {
        return Window.DefWindowProcT(wmDeviceChange, wParam, lParam);
    }

}}}}}//qor::platform::win::gui::view
