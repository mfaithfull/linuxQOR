// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/owner.md

#include "src/configuration/configuration.h"

#include "owner.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool OwnerHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmEnterMenuLoop:
                {
                    bool bTrack = wParam ? true : false;
                    lResult = OnEnterMenuLoop(window, bTrack) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmExitMenuLoop:
                {
                    bool bShortcut = wParam ? true : false;
                    lResult = OnExitMenuLoop(window, bShortcut) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmEnterIdle:
                {
                    Window causeWindow(PrimitiveHandle((void*)(lParam)));
                    lResult = OnEnterIdle(window, wParam, causeWindow) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    bool OwnerHandler::OnEnterIdle(Window& window, unsigned long long wReason, Window& causeWindow)
    {
        return false;
    }

    bool OwnerHandler::OnEnterMenuLoop(Window& window, bool bTrack)
    {
        return false;
    }

    bool OwnerHandler::OnExitMenuLoop(Window& window, bool bShortcut)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
