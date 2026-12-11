// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/focus.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_FOCUS
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_FOCUS

#include "../parts/part.h"
#include "src/framework/event/signals/signal.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) FocusHandler : public BaseWindowPartHandler, public virtual SignalBase
    {
    public:

        FocusHandler() = default;
        virtual ~FocusHandler() noexcept = default;

        qor_pp_signal_func SetFocusSignal(Window& window, Window& otherWindow);
        qor_pp_signal_func KillFocusSignal(Window& window, Window& otherWindow);

        void SetFocus(Window& window);

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool OnSetFocus(Window& window, Window& otherWindow);
        virtual bool OnKillFocus(Window& window, Window& otherWindow);
    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_FOCUS