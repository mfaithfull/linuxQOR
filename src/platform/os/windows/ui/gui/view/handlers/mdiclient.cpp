// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/mdiclient.md

#include "src/configuration/configuration.h"

#include "mdiclient.h"
#include "../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool MDIClientHandler::ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        switch (msg)
        {
            case wmMDIActivate:
            {
                return false;
            }
            case wmMDIDestroy:
            {
                return false;
            }
            case wmMDIGetActive:
            {
                return false;
            }
        }
        return false;
    }

}}}}}//qor::platform::win::gui::view
