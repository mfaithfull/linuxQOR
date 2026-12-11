// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/pointer.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_POINTER
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_POINTER

#include "../parts/part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) PointerHandler : public BaseWindowPartHandler
    {
    public:

        PointerHandler() = default;
        virtual ~PointerHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual bool OnMouseMove(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnLButtonDown(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnLButtonUp(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnLButtonDblClk(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnRButtonDown(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnRButtonUp(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnRButtonDblClk(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnMButtonDown(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnMButtonUp(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnMButtonDblClk(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnMouseWheel(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnCaptureChanged(Window& window, Window& otherWindow);
        virtual bool OnMouseHover(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnMouseLeave(Window& window);

    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_POINTER