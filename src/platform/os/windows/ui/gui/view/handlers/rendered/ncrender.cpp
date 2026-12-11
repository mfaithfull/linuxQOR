// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/ncrender.md

#include "src/configuration/configuration.h"

#include "ncrender.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool NonClientRenderingHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmNCCalcSize:
                {
                    bool indicateValidClientArea = wParam ? true : false;
                    NCCalcSizeParams* ncCalcSizeParams = indicateValidClientArea ? reinterpret_cast<NCCalcSizeParams*>(lParam) : nullptr;
                    Rect* proposedWindowRect = indicateValidClientArea ? nullptr : reinterpret_cast<Rect*>(lParam);
                    long long result = OnNCCalcSize(window, indicateValidClientArea, proposedWindowRect, ncCalcSizeParams);
                    lResult = !indicateValidClientArea ? window.DefWindowProcT(msg, wParam, lParam) : result;
                    return true;
                }
                case wmNCPaint:
                {
                    //wParam = handle to update Region
                    lResult = OnNCPaint(window, wParam) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmNCHitTest:
                {
                    int x = GetXLParam(lParam);//screen relative
                    int y = GetYLParam(lParam);
                    lResult = OnNCHitTest(window, x, y, wParam, lParam);
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    long long NonClientRenderingHandler::OnNCCalcSize(Window& window, bool indicateValidClientArea, Rect* proposedWindowRect, NCCalcSizeParams* ncCalcSizeParams)
    {
        /*Return code/value	Description
        WVR_ALIGNTOP        0x0010      Specifies that the client area of the window is to be preserved and aligned with the top of the new position of the window. For example, to align the client area to the upper-left corner, return the WVR_ALIGNTOP and WVR_ALIGNLEFT values.
        WVR_ALIGNRIGHT      0x0080      Specifies that the client area of the window is to be preserved and aligned with the right side of the new position of the window. For example, to align the client area to the lower-right corner, return the WVR_ALIGNRIGHT and WVR_ALIGNBOTTOM values.
        WVR_ALIGNLEFT       0x0020      Specifies that the client area of the window is to be preserved and aligned with the left side of the new position of the window. For example, to align the client area to the lower-left corner, return the WVR_ALIGNLEFT and WVR_ALIGNBOTTOM values.
        WVR_ALIGNBOTTOM     0x0040      Specifies that the client area of the window is to be preserved and aligned with the bottom of the new position of the window. For example, to align the client area to the top-left corner, return the WVR_ALIGNTOP and WVR_ALIGNLEFT values.
        WVR_HREDRAW         0x0100      Used in combination with any other values, except WVR_VALIDRECTS, causes the window to be completely redrawn if the client rectangle changes size horizontally. This value is similar to CS_HREDRAW class style
        WVR_VREDRAW         0x0200      Used in combination with any other values, except WVR_VALIDRECTS, causes the window to be completely redrawn if the client rectangle changes size vertically. This value is similar to CS_VREDRAW class style
        WVR_REDRAW          0x0300      This value causes the entire window to be redrawn. It is a combination of WVR_HREDRAW and WVR_VREDRAW values.
        WVR_VALIDRECTS      0x0400      This value indicates that, upon return from WM_NCCALCSIZE, the rectangles specified by the rgrc[1] and rgrc[2] members of the NCCALCSIZE_PARAMS structure contain valid destination and source area rectangles, respectively. The system combines these rectangles to calculate the area of the window to be preserved. The system copies any part of the window image that is within the source rectangle and clips the image to the destination rectangle. Both rectangles are in parent-relative or screen-relative coordinates. This flag cannot be combined with any other flags.
                                        This return value allows an application to implement more elaborate client-area preservation strategies, such as centering or preserving a subset of the client area.*/
        return 0;//preserve old client area and align with top left
    }

    bool NonClientRenderingHandler::OnNCPaint(Window& window, unsigned long long wParam)
    {
        //HDC hdc;
        //hdc = GetDCEx(hwnd, (HRGN)wParam, DCX_WINDOW|DCX_INTERSECTRGN);
        // Paint into this DC
        //ReleaseDC(hwnd, hdc);
        return false;
    }

    long long NonClientRenderingHandler::OnNCHitTest(Window& window, int x, int y, unsigned long long wParam, long long lParam)
    {
        /*Return code/value	Description
        HTBORDER        18      In the border of a window that does not have a sizing border.
        HTBOTTOM        15      In the lower-horizontal border of a resizable window (the user can click the mouse to resize the window vertically).
        HTBOTTOMLEFT    16      In the lower-left corner of a border of a resizable window (the user can click the mouse to resize the window diagonally).
        HTBOTTOMRIGHT   17      In the lower-right corner of a border of a resizable window (the user can click the mouse to resize the window diagonally).
        HTCAPTION       2       In a title bar.
        HTCLIENT        1       In a client area.
        HTCLOSE         20      In a Close button.
        HTERROR         -2      On the screen background or on a dividing line between windows (same as HTNOWHERE, except that the DefWindowProc function produces a system beep to indicate an error).
        HTGROWBOX       4       In a size box (same as HTSIZE).
        HTHELP          21      In a Help button.
        HTHSCROLL       6       In a horizontal scroll bar.
        HTLEFT          10      In the left border of a resizable window (the user can click the mouse to resize the window horizontally).
        HTMENU          5       In a menu.
        HTMAXBUTTON     9       In a Maximize button.
        HTMINBUTTON     8       In a Minimize button.
        HTNOWHERE       0       On the screen background or on a dividing line between windows.
        HTREDUCE        8       In a Minimize button.
        HTRIGHT         11      In the right border of a resizable window (the user can click the mouse to resize the window horizontally).
        HTSIZE          4       In a size box (same as HTGROWBOX).
        HTSYSMENU       3       In a window menu or in a Close button in a child window.
        HTTOP           12      In the upper-horizontal border of a window.
        HTTOPLEFT       13      In the upper-left corner of a window border.
        HTTOPRIGHT      14      In the upper-right corner of a window border.
        HTTRANSPARENT   -1      In a window currently covered by another window in the same thread (the message will be sent to underlying windows in the same thread until one of them returns a code that is not HTTRANSPARENT).
        HTVSCROLL       7       In the vertical scroll bar.
        HTZOOM          9       In a Maximize button.*/
        return window.DefWindowProcT(wmNCHitTest, wParam, lParam);
    }

}}}}}//qor::platform::win::gui::view
