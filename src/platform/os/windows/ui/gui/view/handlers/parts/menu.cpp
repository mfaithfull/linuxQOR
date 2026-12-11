// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/menu.md

#include "src/configuration/configuration.h"

#include "menu.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool MenuHandler::ProcessMessage(Window& Wnd, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(Wnd, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmContextMenu:
                {
                    Window wnd(PrimitiveHandle((void*)(wParam)));
                    unsigned short wXPos = LoWord(lParam);
                    unsigned short wYPos = HiWord(lParam);
                    if(!OnContextMenu(Wnd, wnd, wXPos, wYPos))
                    {
                        Wnd.DefWindowProcT(msg, wParam, lParam);
                    }
                    return true;
                }
                case wmInitMenu:
                {
                    Menu menu(PrimitiveHandle((void*)(wParam)));
                    lResult = OnInitMenu(Wnd, menu) ? 0 : Wnd.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmInitMenuPopup:
                {
                    Menu menu(PrimitiveHandle((void*)(wParam)));
                    unsigned short wPos = LoWord(lParam);
                    int bWindowMenu = static_cast<int>(HiWord(lParam));
                    lResult = OnInitMenuPopup(Wnd, menu, wPos, bWindowMenu ? true : false) ? 0 : Wnd.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmUninitMenuPopup:
                {
                    Menu menu(PrimitiveHandle((void*)(wParam)));
                    unsigned short wDestroyedMenu = HiWord(lParam);
                    lResult = OnDestroyedMenuPopup(Wnd, menu, wDestroyedMenu) ? 0 : Wnd.DefWindowProcT(msg,wParam,lParam);
                    return true;
                }
                case wmMenuSelect:
                {
                    unsigned short wIndex = LoWord(wParam);
                    unsigned short wFlags = HiWord(wParam);
                    Menu menu(PrimitiveHandle((void*)(lParam)));
                    lResult = OnMenuSelect(Wnd, menu, wIndex, wFlags) ? 0 : Wnd.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmMenuChar:
                {
                    unsigned short wCharCode = LoWord(wParam);
                    unsigned short wMenuType = HiWord(wParam);
                    Menu menu(PrimitiveHandle((void*)(lParam)));
                    lResult = OnMenuChar(Wnd, menu, wCharCode, wMenuType);
                    return true;
                }
                case wmNextMenu:
                {
                    MDINextMenu* pNextMenu = reinterpret_cast<MDINextMenu*>(lParam);
                    OnNextMenu(Wnd, wParam, pNextMenu);
                    return true;
                }
                case wmMenuGetObject:
                {
                    MenuGetObjectInfo* pMenuObjectInfo = reinterpret_cast<MenuGetObjectInfo*>(lParam);
                    lResult = OnGetObject(Wnd, pMenuObjectInfo);
                    return true;
                }
                case wmMenuRButtonUp:
                {
                    Menu menu(PrimitiveHandle((void*)(lParam)));
                    OnRButtonUp(Wnd, menu, wParam);
                    return true;
                }
                case wmMenuCommand:
                {
                    Menu menu(PrimitiveHandle((void*)(lParam)));

                    unsigned short wItemID = static_cast<unsigned short>(-1);
                    unsigned long long iIndex = 0;
                    /*
                    if (TheSystem().Info().As< SystemInfo >()->IsWindows98orME())
                    {
                        wItemID = LoWord(wParam);
                        iIndex = static_cast<int>(HiWord(wParam));
                    }
                    else
                    {*/
                        iIndex = wParam;
                    //}

                    OnMenuCommand(Wnd, menu, iIndex, wItemID);
                    return true;
                }
                case wmMenuDrag:
                {
                    Menu menu(PrimitiveHandle((void*)(lParam)));
                    lResult = OnMenuDrag(Wnd, menu, static_cast<unsigned short>(wParam));
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    bool MenuHandler::OnContextMenu(Window& Wnd, Window& refWnd, unsigned short wXPos, unsigned short wYPos)
    {
        return false;
    }

    bool MenuHandler::OnInitMenu(Window& Wnd, Menu& refMenu)
    {
        return false;
    }

    bool MenuHandler::OnInitMenuPopup(Window& Wnd, Menu& hMenu, unsigned short wPos, bool bWindowMenu)
    {
        return false;
    }

    bool MenuHandler::OnMenuSelect(Window& Wnd, Menu& hMenu, unsigned short index, unsigned short flags)
    {
        //TODO: when we get here with a non zero index we need to issue an actual command realted to the menu item
        return false;
    }

    long MenuHandler::OnMenuChar(Window& Wnd, Menu& hMenu, unsigned short wCharCode, unsigned short wMenuType)
    {
        /*Return code/value	Description
        MNC_CLOSE   1   Informs the system that it should close the active menu.
        MNC_EXECUTE 2   Informs the system that it should choose the item specified in the low-order word of the return value. The owner window receives a WM_COMMAND message.
        MNC_IGNORE  0   Informs the system that it should discard the character the user pressed and create a short beep on the system speaker.
        MNC_SELECT  3   Informs the system that it should select the item specified in the low-order word of the return value.*/
        return 0;
    }

    void MenuHandler::OnNextMenu(Window& Wnd, unsigned long long wParam, MDINextMenu* nextMenu)
    {
        //Modify both elements of nextMenu to change the next menu
    }

    long MenuHandler::OnGetObject(Window& Wnd, MenuGetObjectInfo* pMenuObjectInfo)
    {
        /*Return code/value	Description
        MNGO_NOERROR        0x00000001      An interface pointer was returned in the pvObj member of MENUGETOBJECTINFO
        MNGO_NOINTERFACE    0x00000000      The interface is not supported.*/
        return 0;
    }

    void MenuHandler::OnRButtonUp(Window& Wnd, Menu& hMenu, unsigned long long wParam)
    {
    }

    void MenuHandler::OnMenuCommand(Window& Wnd, Menu& hMenu, unsigned long long iIndex, unsigned short wItemID)
    {

    }

    long MenuHandler::OnMenuDrag(Window& Wnd, Menu& hMenu, unsigned short wParam)
    {
        /*Return code/value	Description
        MND_CONTINUE        0       Menu should remain active. If the mouse is released, it should be ignored.
        MND_ENDMENU         1       Menu should be ended.*/
        return 0;
    }

    bool MenuHandler::OnDestroyedMenuPopup(Window& Wnd, Menu& hMenu, unsigned short wDestroyedMenu)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
