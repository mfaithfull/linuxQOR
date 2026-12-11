// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/mdiclient.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_MDICLIENT
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_MDICLIENT

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"

#include "abstractwindowhandler.h"
#include "../../window.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) MDIClientHandler : public AbstractWindowHandler
    {
    public:

        MDIClientHandler() = default;
        virtual ~MDIClientHandler() = default;

        virtual bool ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASE
