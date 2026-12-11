// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/ime.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_IME
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_IME

#include "../parts/part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) IMEHandler : public BaseWindowPartHandler
    {
    public:

        IMEHandler() = default;
        virtual ~IMEHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual void OnStartComposition(Window& window);
        virtual void OnEndComposition(Window& window);
        virtual void OnComposition(Window& window, unsigned long long wParam, long long lParam);
        virtual long long OnSetContext(Window& window, unsigned long long wParam, long long lParam);
        virtual long long OnNotify(Window& window, unsigned long long wParam, long long lParam);
        virtual void OnCompositionFull(Window& window);
        virtual void OnSelect(Window& window, unsigned long long wParam, long long lParam);
        virtual void OnChar(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnKeyDown(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnKeyUp(Window& window, unsigned long long wParam, long long lParam);
        virtual long long OnRequest(Window& window, unsigned long long wParam, long long lParam);
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_IME