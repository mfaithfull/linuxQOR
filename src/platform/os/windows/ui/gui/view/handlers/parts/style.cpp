// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/style.md

#include "src/configuration/configuration.h"

#include "style.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool StyleHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmStyleChanging:
                {
                    StyleStruct* style = reinterpret_cast<StyleStruct*>(lParam);
                    bool bExtended = ((wParam == gwlExStyle) ? true : false);
                    lResult = OnStyleChanging(style, bExtended) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmStyleChanged:
                {
                    StyleStruct* style = reinterpret_cast<StyleStruct*>(lParam);
                    bool bExtended = ((wParam == gwlExStyle) ? true : false);
                    lResult = OnStyleChanged(style, bExtended) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    bool StyleHandler::OnStyleChanging(StyleStruct* pStyle, bool bExtended)
    {
        return false;
    }

    bool StyleHandler::OnStyleChanged(StyleStruct* pStyle, bool bExtended)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
