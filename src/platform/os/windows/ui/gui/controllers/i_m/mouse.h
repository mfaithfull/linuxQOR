// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/controllers/i_m/mouse.md

#ifndef QOR_PP_H_WINDOWS_GUI_MOUSE
#define QOR_PP_H_WINDOWS_GUI_MOUSE

#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"
#include "src/platform/os/windows/common/drawing/rect.h"
#include "../../window.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    struct MouseMovePoint
    {
        int   x;
        int   y;
        unsigned long time;
        unsigned long long dwExtraInfo;
    };

    struct TrackMouseEvent
    {
        unsigned long cbSize;
        unsigned long dwFlags;
        void*  hwndTrack;
        unsigned long dwHoverTime;
    };

    class qor_pp_module_interface(QOR_WINGUI) Mouse
    {
    public:

        static Handle GetCapture();
        static unsigned int GetDoubleClickTime();
        static int GetMovePointsEx(unsigned int cbSize, MouseMovePoint* pt, MouseMovePoint* pointBuffer, int pointCount, unsigned long resolution);
        static void _event(unsigned long flags, unsigned long dx, unsigned long dy, unsigned long data, unsigned long long extraInfo);
        static bool ReleaseCapture();
        static bool SetDoubleClickTime(unsigned int interval);
        static bool SwapMouseButton(bool fSwap);
        static bool TrackMouseEvent(struct TrackMouseEvent* eventTrack);
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_MOUSE