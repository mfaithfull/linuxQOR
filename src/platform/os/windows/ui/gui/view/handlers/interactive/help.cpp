// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/help.md

#include "src/configuration/configuration.h"

#include "help.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool HelpHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        switch (msg)
        {
            case wmHelp:
            {
                HelpInfo* helpInfo = reinterpret_cast<HelpInfo*>(lParam);
                if (helpInfo != nullptr)
                {
                    OnHelp(window, *helpInfo);
                }
                lResult = 1;
                return true;
            }
        }

        return false;
    }

    bool HelpHandler::OnHelp(Window& window, HelpInfo& helpInfo)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
