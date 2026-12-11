// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/basetext.md

#include "src/configuration/configuration.h"

#include "basetext.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool BaseTextHandler::ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(Window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmGetTextLength:
                {
                    lResult = OnGetTextLength(Window);
                    return true;
                }
                case wmGetText:
                {
                    lResult = OnGetText(Window, wParam, lParam);
                    return true;
                }
                case wmSetText:
                {
                    lResult = OnSetText(Window, wParam, lParam);
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    long long BaseTextHandler::OnGetTextLength(Window& Window)
    {
        return Window.DefWindowProcT(wmGetTextLength, 0, 0);
    }

    long long BaseTextHandler::OnGetText(Window& Window, unsigned long long wParam, long long lParam)
    {
        return Window.DefWindowProcT(wmGetText, wParam, lParam);
    }

    long long BaseTextHandler::OnSetText(Window& Window, unsigned long long wParam, long long lParam)
    {
        return Window.DefWindowProcT(wmSetText, wParam, lParam);
    }

}}}}}//qor::platform::win::gui::view
