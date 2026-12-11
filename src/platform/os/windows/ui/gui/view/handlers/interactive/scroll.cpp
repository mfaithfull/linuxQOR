// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/scroll.md

#include "src/configuration/configuration.h"

#include "scroll.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool ScrollHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        switch (msg)
        {
            case wmVScroll:
            {
                if(OnVScroll(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
            case wmHScroll:
            {
                if(OnHScroll(window, wParam, lParam))
                {
                    lResult = 0;
                }
                return true;
            }
        }

        return false;
    }

    bool ScrollHandler::OnVScroll(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool ScrollHandler::OnHScroll(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
