// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/cursor.md

#include "src/configuration/configuration.h"

#include "cursor.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    CursorHandler::CursorHandler() : BaseWindowPartHandler()
    {
    }

    bool CursorHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmSetCursor:
                {
                    Window wndOver(PrimitiveHandle((void*)(wParam)));
                    unsigned short hitTestCode = LoWord( lParam );
                    unsigned short mouseMsgId = HiWord( lParam );
                    lResult = OnSetCursor(window, wndOver, hitTestCode, mouseMsgId) ? 1 : 0;
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    bool CursorHandler::OnSetCursor(Window& window, Window& wndOver, unsigned short hitTestCode, unsigned short mouseMsgId)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
