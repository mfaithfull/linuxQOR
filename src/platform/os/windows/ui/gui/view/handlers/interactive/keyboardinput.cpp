// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/keyboardinput.md

#include "src/configuration/configuration.h"

#include "keyboardinput.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool KeyboardHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        switch (msg)
        {
            case wmInputLangChangeRequest:
            {
                if(!OnInputLangChangeRequest(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmInputLangChange:
            {
                if(OnInputLangChange(window, wParam, lParam))
                {
                    lResult = 1;
                }
                return true;
            }
            case wmKeyDown:
            {
                if(OnKeyDown(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmKeyUp:
            {
                if(OnKeyUp(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmChar:
            {
                if(OnChar(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmDeadChar:
            {
                if(OnDeadChar(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmSysKeyDown:
            {
                if(OnSysKeyDown(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmSysKeyUp:
            {
                if(OnSysKeyUp(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmSysChar:
            {
                if(OnSysChar(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmSysDeadChar:
            {
                if(OnSysDeadChar(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
        }

        return false;
    }

    bool KeyboardHandler::OnInputLangChangeRequest(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
        //To accept
        //window.DefWindowProcT(wmInputLangChangeRequest, wParam, lParam);
        //return true;
    }

    bool KeyboardHandler::OnInputLangChange(Window& window, unsigned long long wParam, long long lParam)
    {
        //window.DefWindowProcT(wmInputLangChange, wParam, lParam);
        return false;
    }

    bool KeyboardHandler::OnKeyDown(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool KeyboardHandler::OnKeyUp(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool KeyboardHandler::OnChar(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool KeyboardHandler::OnDeadChar(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool KeyboardHandler::OnSysKeyDown(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool KeyboardHandler::OnSysKeyUp(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool KeyboardHandler::OnSysChar(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool KeyboardHandler::OnSysDeadChar(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
