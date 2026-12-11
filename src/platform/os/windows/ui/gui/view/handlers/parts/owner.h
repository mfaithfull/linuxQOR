// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/owner.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_OWNER
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_OWNER

#include "part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) OwnerHandler : public BaseWindowPartHandler
    {
    public:

        OwnerHandler() = default;
        virtual ~OwnerHandler() noexcept = default;
        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool OnEnterIdle(Window& window, unsigned long long wReason, Window& causeWnd);
        virtual bool OnEnterMenuLoop(Window& window, bool bTrack);
        virtual bool OnExitMenuLoop(Window& window, bool bShortcut);

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_OWNER
