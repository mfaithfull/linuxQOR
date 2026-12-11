// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/dialoghandler.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_DIALOG
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_DIALOG

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"

#include "abstractwindowhandler.h"
#include "../../window.h"
#include "parts/style.h"
#include "parts/basetext.h"
#include "parts/owner.h"
#include "parts/timer.h"
#include "parts/user.h"
#include "parts/devicechange.h"
#include "parts/menu.h"
#include "parts/lifetime.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) DialogHandler
    {
    public:

        DialogHandler();
        virtual ~DialogHandler() = default;

        virtual bool ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        bool HandleMessage(Window& Window, long long& lResult, unsigned int uMsg, unsigned long long wParam, long long lParam);

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_DIALOG