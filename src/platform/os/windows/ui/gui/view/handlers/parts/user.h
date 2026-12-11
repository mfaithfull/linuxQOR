// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/user.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_USER
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_USER

#include "part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) UserHandler : public BaseWindowPartHandler
    {
    public:

        UserHandler();
        virtual ~UserHandler() noexcept = default;
        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int uMsg, unsigned long long wParam, long long lParam);
        virtual bool OnUserChanged(Window& window);

    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_USER
