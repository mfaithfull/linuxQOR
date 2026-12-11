// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/ncpointer.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_NCPOINTER
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_NCPOINTER

#include "../parts/part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) NCPointerHandler : public BaseWindowPartHandler
    {
    public:

        NCPointerHandler() = default;
        virtual ~NCPointerHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual bool OnNCMouseMove(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnNCLButtonDown(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnNCLButtonUp(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnNCLButtonDblClk(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnNCRButtonDown(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnNCRButtonUp(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnNCRButtonDblClk(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnNCMButtonDown(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnNCMButtonUp(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnNCMButtonDblClk(Window& window, unsigned long long wParam, long long lParam);

    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_NCPOINTER