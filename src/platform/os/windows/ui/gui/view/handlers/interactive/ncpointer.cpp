// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/ncpointer.md

#include "src/configuration/configuration.h"

#include "ncpointer.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool NCPointerHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        switch (msg)
        {
            case wmNCMouseMove:
            {
                if(OnNCMouseMove(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmNCLButtonDown:
            {
                if(OnNCLButtonDown(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmNCLButtonUp:
            {
                if(OnNCLButtonUp(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmNCLButtonDblClk:
            {
                if(OnNCLButtonDblClk(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmNCRButtonDown:
            {
                if(OnNCRButtonDown(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmNCRButtonUp:
            {
                if(OnNCRButtonUp(window, wParam, lParam))
                {
                   lResult = 0;
                }
                return true;
            }
            case wmNCRButtonDblClk:
            {
                if(OnNCRButtonDblClk(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmNCMButtonDown:
            {
                if(OnNCMButtonDown(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmNCMButtonUp:
            {
                if(OnNCMButtonUp(window, wParam, lParam))
                {
                   lResult = 0;
                }
                return true;
            }
            case wmNCMButtonDblClk:
            {
                if(OnNCMButtonDblClk(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
        }

        return false;
    }

    bool NCPointerHandler::OnNCMouseMove(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool NCPointerHandler::OnNCLButtonDown(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool NCPointerHandler::OnNCLButtonUp(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool NCPointerHandler::OnNCLButtonDblClk(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool NCPointerHandler::OnNCRButtonDown(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool NCPointerHandler::OnNCRButtonUp(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool NCPointerHandler::OnNCRButtonDblClk(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool NCPointerHandler::OnNCMButtonDown(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool NCPointerHandler::OnNCMButtonUp(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool NCPointerHandler::OnNCMButtonDblClk(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
