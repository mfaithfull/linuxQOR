// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/dwm.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_DWM
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_DWM

#include "../parts/part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) DesktopWindowManagerHandler : public BaseWindowPartHandler
    {
    public:

        DesktopWindowManagerHandler() = default;
        virtual ~DesktopWindowManagerHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool OnCompositionChanged(Window& window);
        virtual bool OnNonClientRenderingChanged(Window& window, bool enabled);
        virtual bool OnColorizationColourChanged(Window& window, unsigned long long wParam, long long lParam);
        virtual bool OnWindowMaximizedChange(Window& window, bool maximized);
        virtual bool OnSendIconicThumbnail(Window& window, int xMax, int yMax);
        virtual bool OnSendIconicLivePreviewBitmap(Window& window);
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_DWM
