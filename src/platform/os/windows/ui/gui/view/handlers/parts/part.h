// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/part.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_PART
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_PART

#include "../../../window.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) BaseWindowPartHandler
    {
    public:

        BaseWindowPartHandler();
        virtual ~BaseWindowPartHandler() = default;
        virtual BaseWindowPartHandler* HookHandler(BaseWindowPartHandler* handler);
        bool ProcessHook(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

    protected:

        BaseWindowPartHandler* m_nextHookHandler{nullptr};

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_PART
