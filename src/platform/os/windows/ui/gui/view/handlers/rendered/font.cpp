// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/font.md

#include "src/configuration/configuration.h"

#include "font.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool FontHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmSetFont:
                {
                    Font font(PrimitiveHandle((void*)(wParam)), false);
                    bool bRedraw = LoWord(lParam) ? true : false;
                    OnSetFont(window, font, bRedraw);
                    return true;
                }
                case wmGetFont:
                {
                    PrimitiveHandle fontHandle = OnGetFont(window);
                    lResult = reinterpret_cast<long long>(fontHandle.Use());
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    void FontHandler::OnSetFont(Window& window, Font font, bool bRedraw)
    {
    }

    PrimitiveHandle FontHandler::OnGetFont(Window& window)
    {
        return PrimitiveHandle(0);
    }

}}}}}//qor::platform::win::gui::view
