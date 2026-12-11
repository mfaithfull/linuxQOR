// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/menu.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_MENU
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_MENU

#include "part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    struct MDINextMenu
    {
        void*   hmenuIn;
        void*   hmenuNext;
        void*   hwndNext;
    };

    struct MenuGetObjectInfo
    {
        unsigned long dwFlags;
        unsigned int uPos;
        void* hmenu;
        void* riid;
        void* pvObj;
    };

    class qor_pp_module_interface(QOR_WINGUI) MenuHandler : public BaseWindowPartHandler
    {
    public:

        MenuHandler() = default;
        virtual ~MenuHandler() noexcept = default;

        virtual bool ProcessMessage(Window& Wnd, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool OnContextMenu(Window& Wnd, Window& refWnd, unsigned short wXPos, unsigned short wYPos);
        virtual bool OnInitMenu(Window& Wnd, Menu& refMenu);
        virtual bool OnInitMenuPopup(Window& Wnd, Menu& hMenu, unsigned short wPos, bool bWindowMenu);
        virtual bool OnMenuSelect(Window& Wnd, Menu& hMenu, unsigned short index, unsigned short flags);
        virtual long OnMenuChar(Window& Wnd, Menu& hMenu, unsigned short wCharCode, unsigned short wMenuType);
        virtual void OnNextMenu(Window& Wnd, unsigned long long wParam, MDINextMenu* nextMenu);
        virtual long OnGetObject(Window& Wnd, MenuGetObjectInfo* pMenuObjectInfo);
        virtual void OnRButtonUp(Window& Wnd, Menu& hMenu, unsigned long long wParam);
        virtual void OnMenuCommand(Window& Wnd, Menu& hMenu, unsigned long long iIndex, unsigned short wItemID);
        virtual long OnMenuDrag(Window& Wnd, Menu& hMenu, unsigned short wParam);
        virtual bool OnDestroyedMenuPopup(Window& Wnd, Menu& hMenu, unsigned short wDestroyedMenu);

    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_MENU
