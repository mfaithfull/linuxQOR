// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/focus.md

#include "src/configuration/configuration.h"

#include "focus.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    qor_pp_signal_func FocusHandler::SetFocusSignal(Window& window, Window& otherWindow)
    {
        qor_pp_signal(SetFocusSignal, window, otherWindow);
    }

    qor_pp_signal_func FocusHandler::KillFocusSignal(Window& window, Window& otherWindow)
    {
        qor_pp_signal(KillFocusSignal, window, otherWindow);
    }

    void FocusHandler::SetFocus(Window& window)
    {
        //TODO:
        //window.SetFocus();
    }

    bool FocusHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        switch (msg)
        {
            case wmSetFocus:
            {
                Window otherWindow(PrimitiveHandle((void*)(wParam)));
                if(OnSetFocus(window, otherWindow))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmKillFocus:
            {
                Window otherWindow(PrimitiveHandle((void*)(wParam)));
                if(OnKillFocus(window, otherWindow))
                {
                    lResult = 0;
                }
                return true;
            }
        }

        return false;
    }

    bool FocusHandler::OnSetFocus(Window& window, Window& otherWindow)
    {
        SetFocusSignal(window, otherWindow);
        return true;
    }

    bool FocusHandler::OnKillFocus(Window& window, Window& otherWindow)
    {
        KillFocusSignal(window, otherWindow);
        return true;
    }

}}}}}//qor::platform::win::gui::view
