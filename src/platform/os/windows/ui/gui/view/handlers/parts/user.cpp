// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/user.md

#include "src/configuration/configuration.h"

#include "user.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    UserHandler::UserHandler() : BaseWindowPartHandler()
    {
    }

    bool UserHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmUserChanged:
                {
                    lResult = OnUserChanged(window) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    //Not supported as of Windows Vista
    bool UserHandler::OnUserChanged(Window& window)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
