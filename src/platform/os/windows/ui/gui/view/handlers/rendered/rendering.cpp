// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/rendering.md

#include "src/configuration/configuration.h"

#include "rendering.h"
#include "../../messages.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/icon.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool RenderingHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmPaint:
                {
                    if(OnPaint(window))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmSetRedraw:
                {
                    bool bRedraw = ((wParam == 1) ? true : false);
                    if(OnSetRedraw(window, bRedraw))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmEraseBackground:
                {
                    DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                    if(OnEraseBackground(window, dc))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmSysColorChange:
                {
                    if(OnSysColourChange(window))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmShowWindow:
                {
                    bool bShow = wParam ? true : false;
                    if(OnShow(window, bShow, lParam))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmGetMinMaxInfo:
                {
                    MinMaxInfo* minMaxInfo = reinterpret_cast<MinMaxInfo*>(lParam);
                    if(OnGetMinMaxInfo(window, minMaxInfo))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmWindowPosChanging:
                {
                    WindowPos* pWindowPos = reinterpret_cast<WindowPos*>(lParam);
                    if(OnWindowPosChanging(window, pWindowPos))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmWindowPosChanged:
                {
                    WindowPos* pWindowPos = reinterpret_cast<WindowPos*>(lParam);
                    if(OnWindowPosChanged(window, pWindowPos))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmDisplayChange:
                {
                    unsigned short wBitsPP = static_cast<unsigned short>(wParam);
                    unsigned short hRes = LoWord(lParam);
                    unsigned short vRes = HiWord(lParam);
                    OnDisplayChange(window, wBitsPP, hRes, vRes);
                    return true;
                }
                case wmGetIcon:
                {
                    /*ICON_BIG
                    1
                    Retrieve the large icon for the window.
                    ICON_SMALL
                    0
                    Retrieve the small icon for the window.
                    ICON_SMALL2
                    2*/
                    unsigned int icon = static_cast<unsigned int>(wParam);
                    long long dpi = lParam;
                    lResult = OnGetIcon(window, icon, dpi);
                    return true;
                }
                case wmSetIcon:
                {
                    Icon icon(PrimitiveHandle((void*)(lParam)));
                    unsigned long long size = wParam;
                    lResult = OnSetIcon(window, size, icon);
                    return true;
                }
                case wmSyncPaint:
                {
                    if(OnSyncPaint(window))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmSizing:
                {
                    Rect* rect = reinterpret_cast<Rect*>(lParam);
                    if(OnSizing(window, wParam, rect))
                    {
                        lResult = 1;
                    }
                    return true;
                }
                case wmMoving:
                {
                    Rect* rect = reinterpret_cast<Rect*>(lParam);
                    if(OnMoving(window, rect))
                    {
                        lResult = 1;
                    }
                    return true;
                }
                case wmQueryNewPalette:
                {
                    lResult = OnQueryNewPalette(window) ? 1 : 0;
                    return true;
                }
                case wmPaletteIsChanging:
                {
                    Window win(PrimitiveHandle((void*)(wParam)));
                    if(OnPaletteChanging(win))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmPaletteChanged:
                {
                    Window win(PrimitiveHandle((void*)(wParam)));
                    OnPaletteChanged(win);
                    return true;
                }
                case wmPrint:
                {
                    DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                    if(OnPrint(window, dc, lParam))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmPrintClient:
                {
                    DeviceContext dc(PrimitiveHandle((void*)(wParam)), false);
                    if(OnPrintClient(window, dc, lParam))
                    {
                        lResult = 0;
                    }
                    return true;
                }
                case wmSize:
                {
                    OnSize(window, wParam, lParam);
                    lResult = 0;
                    return true;
                }
                case wmMove:
                {
                    OnMove(window, LoWord(lParam), HiWord(lParam));
                    lResult = 0;
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    void RenderingHandler::OnSize(Window& window, unsigned long long wParam, long long lParam)
    {
        window.DefWindowProcT(wmSize, wParam, lParam);
    }

    void RenderingHandler::OnMove(Window& window, unsigned short wXPos, unsigned short wYPos)
    {
        window.DefWindowProcT(wmMove, 0, MakeLong(wXPos, wYPos));
    }

    bool RenderingHandler::OnPaint(Window& window)
    {
        return false;
    }

    bool RenderingHandler::OnSetRedraw(Window& window, bool bRedraw)
    {
        return false;
    }

    bool RenderingHandler::OnEraseBackground(Window& window, DeviceContext& dc)
    {
        return false;
    }

    bool RenderingHandler::OnSysColourChange(Window& window)
    {
        //TODO: Forward to all children and regen all SysColour Brushes
        return false;
    }

    bool RenderingHandler::OnShow(Window& window, bool bShow, long long lParam)
    {
        return false;
    }

    bool RenderingHandler::OnGetMinMaxInfo(Window& window, MinMaxInfo* pMinMaxInfo)
    {
        return false;
    }

    bool RenderingHandler::OnWindowPosChanging(Window& window, WindowPos* pWindowPos)
    {
        return false;
    }

    bool RenderingHandler::OnWindowPosChanged(Window& window, WindowPos* pWindowPos)
    {
        return false;
    }

    void RenderingHandler::OnDisplayChange(Window& window, unsigned short wBitsPP, unsigned short hRes, unsigned short vRes)
    {
    }

    long RenderingHandler::OnGetIcon(Window& window, unsigned icon, long long dpi)
    {
        return 0;
    }

    long RenderingHandler::OnSetIcon(Window& window, unsigned long long wParam, Icon& Icon)
    {
        return 0;//Must be previous icon handle
    }

    bool RenderingHandler::OnSyncPaint(Window& window)
    {
        return false;
    }

    bool RenderingHandler::OnSizing(Window& window, unsigned long long edge, Rect* pRect)
    {
        return false;
    }

    bool RenderingHandler::OnMoving(Window& window, Rect* pRect)
    {
        return false;
    }

    bool RenderingHandler::OnQueryNewPalette(Window& window)
    {
        /*The WM_QUERYNEWPALETTE message informs a window that it is about to receive
        the keyboard focus, giving the window the opportunity to realize its logical
        palette when it receives the focus. */

        /*If the window realizes its logical palette, it must return TRUE; otherwise,
        it must return FALSE.*/
        return false;
    }

    bool RenderingHandler::OnPaletteChanging(Window& window)
    {
        /*The WM_PALETTEISCHANGING message informs applications that an application
        is going to realize its logical palette.*/
        return false;
    }

    void RenderingHandler::OnPaletteChanged(Window& window)
    {
        /*The WM_PALETTECHANGED message is sent to all top-level and overlapped
        windows after the window with the keyboard focus has realized its logical
        palette, thereby changing the system palette. This message enables a window
        that uses a color palette but does not have the keyboard focus to realize
        its logical palette and update its client area.*/
    }

    bool RenderingHandler::OnPrint(Window& window, DeviceContext& dc, long long lParam)
    {
        return false;
    }

    bool RenderingHandler::OnPrintClient(Window& window, DeviceContext& dc, long long lParam)
    {
        //The WM_PRINTCLIENT message is sent to a window to request
        //that it draw its client area in the specified device context,
        //most commonly in a printer device context.
        return false;
    }

}}}}}//qor::platform::win::gui::view
