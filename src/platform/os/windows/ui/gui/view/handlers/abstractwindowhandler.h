// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/abstractwindowhandler.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_ABSTRACT
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_ABSTRACT

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"

namespace qor{ namespace platform { namespace win{
    class qor_pp_module_interface(QOR_WINGUI) Window;
}}}//qor::platform::nswindow

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) AbstractWindowHandler
    {
    public:

        AbstractWindowHandler() = default;
        virtual ~AbstractWindowHandler() noexcept = default;

        virtual bool ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam) = 0;

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_ABSTRACT