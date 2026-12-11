// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/base.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASE
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASE

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"

#include "abstractwindowhandler.h"
#include "../../window.h"
#include "parts/style.h"
#include "parts/basetext.h"
#include "parts/owner.h"
#include "parts/timer.h"
#include "parts/user.h"
#include "parts/devicechange.h"
#include "parts/menu.h"
#include "parts/lifetime.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) BaseWindowHandler : public AbstractWindowHandler
    {
    public:

        BaseWindowHandler();
        virtual ~BaseWindowHandler() = default;

        bool ProcessHook(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        bool HandleMessage(Window& Window, long long& lResult, unsigned int uMsg, unsigned long long wParam, long long lParam);
        virtual BaseWindowHandler* HookController(BaseWindowHandler* controller);

        ref_of< LifetimeHandler >::type m_lifetime;
        ref_of< StyleHandler >::type m_style;
        ref_of< UserHandler >::type m_user;
        ref_of< BaseTextHandler >::type m_baseText;
        ref_of< OwnerHandler >::type m_owner;
        ref_of< TimerHandler >::type m_timer;
        ref_of< DeviceChangeHandler >::type m_deviceChange;
        ref_of< MenuHandler >::type m_menu;

    protected:

        BaseWindowHandler* m_nextHookController;

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASE