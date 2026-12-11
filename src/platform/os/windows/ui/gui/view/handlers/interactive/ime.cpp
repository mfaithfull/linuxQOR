// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/ime.md

#include "src/configuration/configuration.h"

#include "ime.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool IMEHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        switch (msg)
        {
            case wmIMEStartComposition:
            {
                OnStartComposition(window);
                return true;
            }
            case wmIMEEndComposition:
            {
                OnEndComposition(window);
                return true;
            }
            case wmIMEComposition:
            {
                OnComposition(window, wParam, lParam);
                return true;
            }
            case wmIMESetContext:
            {
                lResult = OnSetContext(window, wParam, lParam);
                return true;
            }
            case wmIMENotify:
            {
                lResult = OnNotify(window, wParam, lParam);
                return true;
            }
            case wmIMECompositionFull:
            {
                OnCompositionFull(window);
                return true;
            }
            case wmIMESelect:
            {
                OnSelect(window, wParam, lParam);
                return true;
            }
            case wmIMEChar:
            {
                //wParam;//DBCS or UNICODE
                /*
                unsigned short wRepeatCount = LOWORD( lParam );
                BYTE byScanCode = ( HIWORD( lParam ) & 0x00FF );
                BYTE byFlags = ( ( HIWORD( lParam ) ) >> 8 );
                bool bExtended = ( byFlags & 0x01 ) ? true : false;
                bool bContextCode = ( byFlags & 0x20 ) ? true : false;
                bool bPreviousState = ( byFlags & 0x40 ) ? true : false;
                bool bTransitionState = ( byFlags & 0x80 ) ? true : false;*/
                OnChar(window, wParam, lParam);
                lResult = 0;
                return true;
            }
            case wmIMEKeyDown:
            {
                if(OnKeyDown(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmIMEKeyUp:
            {
                if(OnKeyUp(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmIMERequest:
            {
                lResult = OnRequest(window, wParam, lParam);
                return true;
            }
        }

        return false;
    }

    void IMEHandler::OnStartComposition(Window& window)
    {
        window.DefWindowProcT(wmIMEStartComposition, 0, 0);
    }

    void IMEHandler::OnEndComposition(Window& window)
    {
        window.DefWindowProcT(wmIMEEndComposition, 0, 0);
    }

    void IMEHandler::OnComposition(Window& window, unsigned long long wParam, long long lParam)
    {
        window.DefWindowProcT(wmIMEComposition , wParam, lParam);
    }

    long long IMEHandler::OnSetContext(Window& window, unsigned long long wParam, long long lParam)
    {
        return window.DefWindowProcT(wmIMESetContext, wParam, lParam);
    }

    long long IMEHandler::OnNotify(Window& window, unsigned long long wParam, long long lParam)
    {
        return window.DefWindowProcT(wmIMENotify, wParam, lParam);
    }

    void IMEHandler::OnCompositionFull(Window& window)
    {
    }

    void IMEHandler::OnSelect(Window& window, unsigned long long wParam, long long lParam)
    {
        window.DefWindowProcT(wmIMESelect, wParam, lParam);
    }

    void IMEHandler::OnChar(Window& window, unsigned long long wParam, long long lParam)
    {
        window.DefWindowProcT(wmIMEChar, wParam, lParam);
    }

    bool IMEHandler::OnKeyDown(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool IMEHandler::OnKeyUp(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    long long IMEHandler::OnRequest(Window& window, unsigned long long wParam, long long lParam)
    {
        return window.DefWindowProcT(wmIMERequest, wParam, lParam);
    }

}}}}}//qor::platform::win::gui::view
