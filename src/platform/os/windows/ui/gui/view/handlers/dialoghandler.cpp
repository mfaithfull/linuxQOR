// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/dialoghandler.md

#include "src/configuration/configuration.h"

#include "dialoghandler.h"
#include "../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    DialogHandler::DialogHandler()
    {
    }

    bool DialogHandler::ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
		return HandleMessage(Window, lResult, msg, wParam, lParam);
    }

    //Handle the base messages here.
    bool DialogHandler::HandleMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
