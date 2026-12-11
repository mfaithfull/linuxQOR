// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/timer.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_TIMER
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_TIMER

#include "part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) TimerHandler : public BaseWindowPartHandler
    {
    public:

        TimerHandler() = default;
        virtual ~TimerHandler() noexcept = default;
        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int uMsg, unsigned long long wParam, long long lParam);
        virtual bool OnTimer(Window& window, unsigned long long wParam, long long lParam);

    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_TIMER
