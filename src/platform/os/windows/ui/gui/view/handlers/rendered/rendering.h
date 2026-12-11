// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/rendering.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_RENDERING
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_RENDERING

#include "../parts/part.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/icon.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    struct MinMaxInfo
    {
        Point ptReserved;
        Point ptMaxSize;
        Point ptMaxPosition;
        Point ptMinTrackSize;
        Point ptMaxTrackSize;
    };

    struct WindowPos
    {
        void*           hwnd;
        void*           hwndInsertAfter;
        int             x;
        int             y;
        int             cx;
        int             cy;
        unsigned int    flags;
    };

    class qor_pp_module_interface(QOR_WINGUI) RenderingHandler : public BaseWindowPartHandler
    {
    public:

        RenderingHandler() = default;
        virtual ~RenderingHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual void OnSize(Window& window, unsigned long long wParam, long long lParam);
        virtual void OnMove(Window& window, unsigned short wXPos, unsigned short wYPos);
        virtual bool OnPaint(Window& window);
        virtual bool OnSetRedraw(Window& window, bool bRedraw);
        virtual bool OnEraseBackground(Window& window, DeviceContext& dc);
        virtual bool OnSysColourChange(Window& window);
        virtual bool OnShow(Window& window, bool bShow, long long lParam);
        virtual bool OnGetMinMaxInfo(Window& window, MinMaxInfo* pMinMaxInfo);
        virtual bool OnWindowPosChanging(Window& window, WindowPos* pWindowPos);
        virtual bool OnWindowPosChanged(Window& window, WindowPos* pWindowPos);
        virtual void OnDisplayChange(Window& window, unsigned short wBitsPP, unsigned short hRes, unsigned short vRes);
        virtual long OnGetIcon(Window& window, unsigned icon, long long dpi);
        virtual long OnSetIcon(Window& window, unsigned long long wParam, Icon& icon);
        virtual bool OnSyncPaint(Window& window);
        virtual bool OnSizing(Window& window, unsigned long long wParam, Rect* pRect);
        virtual bool OnMoving(Window& window, Rect* pRect);
        virtual bool OnQueryNewPalette(Window& window);
        virtual bool OnPaletteChanging(Window& window);
        virtual void OnPaletteChanged(Window& window);
        virtual bool OnPrint(Window& window, DeviceContext& dc, long long lParam);
        virtual bool OnPrintClient(Window& window, DeviceContext& dc, long long lParam);

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_RENDERING