// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/timer.md

#include "src/configuration/configuration.h"

#include "timer.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool TimerHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmTimer:
                {
                    lResult = OnTimer(window, wParam, lParam) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    bool TimerHandler::OnTimer(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
