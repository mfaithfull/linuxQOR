// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/style.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_STYLE
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_STYLE

#include "part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) StyleHandler : public BaseWindowPartHandler
    {
    public:

        struct StyleStruct
        {
            unsigned long   styleOld;
            unsigned long   styleNew;
        };

        StyleHandler() = default;
        virtual ~StyleHandler() noexcept = default;
        virtual bool ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool OnStyleChanging(StyleStruct* pStyle, bool bExtended);
        virtual bool OnStyleChanged(StyleStruct* pStyle, bool bExtended);

    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_STYLE
