// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/lifetime.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_LIFETIME
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_LIFETIME

#include "part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    struct CreateStruct
    {
        void*           lpCreateParams;
        void*           hInstance;
        void*           hMenu;
        void*           hwndParent;
        int             cy;
        int             cx;
        int             y;
        int             x;
        long            style;
        const TCHAR*    lpszName;
        const TCHAR*    lpszClass;
        unsigned long   dwExStyle;
    };

    class qor_pp_module_interface(QOR_WINGUI) LifetimeHandler : public BaseWindowPartHandler
    {
    public:

        LifetimeHandler() = default;
        virtual ~LifetimeHandler() noexcept = default;

        virtual bool ProcessMessage(Window& Wnd, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual void OnSystemError(Window& Window, long long& lResult, unsigned int uMsg, unsigned long long wParam, long long lParam);
        virtual bool OnCreate(Window& window, CreateStruct* pCreateStruct);
        virtual bool OnEnable(Window& Window, bool bEnable);
        virtual bool OnClose(Window& Window);
        virtual long long OnDestroy(Window& Window, unsigned int uMsg, unsigned long long wParam, long long lParam);
        virtual long long OnActivate(Window& Window, unsigned int uMsg, unsigned long long wParam, long long lParam);
        virtual long long OnMouseActivate(Window& Window, unsigned int uMsg, unsigned long long wParam, long long lParam);
    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_LIFETIME
