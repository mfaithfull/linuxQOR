// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/a_h/caret.md

#ifndef QOR_PP_H_WINDOWS_GUI_CARET
#define QOR_PP_H_WINDOWS_GUI_CARET

#include <string>

#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/common/drawing/rect.h"
#include "src/platform/os/windows/common/drawing/point.h"
#include "src/platform/os/windows/ui/gui/window.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) Caret
    {
    public:

        static bool Create(Window& window, Handle* bitmap, int width, int height);
        static bool Destroy();
        static unsigned int GetBlinkTime();
        static bool SetBlinkTime(unsigned int umseconds);
        static bool GetPosition(Point& pt);
        static bool SetPosition(int x, int y);
        static bool Show(Handle& hWnd);
        static bool Hide(Handle& hWnd);
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_CARET
