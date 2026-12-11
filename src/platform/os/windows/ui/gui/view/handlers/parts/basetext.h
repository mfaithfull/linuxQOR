// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/basetext.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_TEXT
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_TEXT

#include "part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) BaseTextHandler : public BaseWindowPartHandler
    {
    public:

        BaseTextHandler() = default;
        virtual ~BaseTextHandler() = default;
        virtual bool ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual long long OnGetTextLength(Window& Window);
        virtual long long OnGetText(Window& Window, unsigned long long wParam, long long lParam);
        virtual long long OnSetText(Window& Window, unsigned long long wParam, long long lParam);
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_TEXT
