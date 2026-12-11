// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/keyboardinput.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_KEYBOARD
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_KEYBOARD

#include "../parts/part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) KeyboardHandler : public BaseWindowPartHandler
    {
    public:

        KeyboardHandler() = default;
        virtual ~KeyboardHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual bool OnInputLangChangeRequest(Window& Window, unsigned long long wParam, long long lParam);
        virtual bool OnInputLangChange(Window& Window, unsigned long long wParam, long long lParam);
        virtual bool OnKeyDown(Window& Window, unsigned long long wParam, long long lParam);
        virtual bool OnKeyUp(Window& Window, unsigned long long wParam, long long lParam);
        virtual bool OnChar(Window& Window, unsigned long long wParam, long long lParam);
        virtual bool OnDeadChar(Window& Window, unsigned long long wParam, long long lParam);
        virtual bool OnSysKeyDown(Window& Window, unsigned long long wParam, long long lParam);
        virtual bool OnSysKeyUp(Window& Window, unsigned long long wParam, long long lParam);
        virtual bool OnSysChar(Window& Window, unsigned long long wParam, long long lParam);
        virtual bool OnSysDeadChar(Window& Window, unsigned long long wParam, long long lParam);

    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_KEYBOARD