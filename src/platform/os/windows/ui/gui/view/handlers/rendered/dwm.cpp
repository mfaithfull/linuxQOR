// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/dwm.md

#include "src/configuration/configuration.h"

#include "dwm.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool DesktopWindowManagerHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(!ProcessHook(window, lResult, msg, wParam, lParam))
        {
            switch (msg)
            {
                case wmDWMCompositionChanged://Informs all top-level windows that DWM composition has been enabled or disabled.
                {
                    lResult = OnCompositionChanged(window) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmDWMNonClientRenderingChanged://Sent when the non-client area rendering policy has changed.
                {
                    bool enabled = wParam ? true : false;
                    lResult = OnNonClientRenderingChanged(window, enabled) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmDWMColorizationColourChanged://Informs all top-level windows that the colorization color has changed.
                {
                    lResult = OnColorizationColourChanged(window, wParam, lParam) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmDWMWindowMaximizedChange://Sent when a DWM composed window is maximized.
                {
                    bool maximized = wParam ? true : false;
                    lResult = OnWindowMaximizedChange(window, maximized) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmDWMSendIconicThumbnail://Instructs a window to provide a static bitmap to use as a thumbnail representation of that window.
                {
                    int xMax = HiWord(lParam);
                    int yMax = LoWord(lParam);

                    lResult = OnSendIconicThumbnail(window, xMax, yMax) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
                case wmDWMSendIconicLivePreviewBitmap://Instructs a window to provide a static bitmap to use as a live preview (also known as a Peek preview) of that window.
                {
                    lResult = OnSendIconicLivePreviewBitmap(window) ? 0 : window.DefWindowProcT(msg, wParam, lParam);
                    return true;
                }
            }
            return false;
        }
        return true;
    }

    bool DesktopWindowManagerHandler::OnCompositionChanged(Window& window)
    {
        return false;
    }

    bool DesktopWindowManagerHandler::OnNonClientRenderingChanged(Window& window, bool enabled)
    {
        return false;
    }

    bool DesktopWindowManagerHandler::OnColorizationColourChanged(Window& window, unsigned long long wParam, long long lParam)
    {
        return false;
    }

    bool DesktopWindowManagerHandler::OnWindowMaximizedChange(Window& window, bool maximized)
    {
        return false;
    }

    bool DesktopWindowManagerHandler::OnSendIconicThumbnail(Window& window, int xMax, int yMax)
    {
        return false;
    }

    bool DesktopWindowManagerHandler::OnSendIconicLivePreviewBitmap(Window& window)
    {
        // This window is being asked to provide a bitmap to show in Peek preview.
        // This indicates the thumbnail in the taskbar is being previewed.
        /*
        Rect rectWindow = {0, 0, 0, 0};
        if (window.GetClientRect(rectWindow))
        {
            int width = rectWindow.m_right - rectWindow.m_left;
            int height = rectWindow.m_bottom - rectWindow.m_top;
        }
        */
        /*
        hbm = CreateDIB(width, height);
        if (hbm)
        {
            hr = DwmSetIconicLivePreviewBitmap(hwnd, hbm, NULL, DWM_SIT_DISPLAYFRAME);
            DeleteObject(hbm);
        }*/
        return false;
    }

}}}}}//qor::platform::win::gui::view