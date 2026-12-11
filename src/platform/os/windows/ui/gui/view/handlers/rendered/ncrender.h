// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/ncrender.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_NCRENDER
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_NCRENDER

#include "../parts/part.h"
#include "rendering.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    struct NCCalcSizeParams
    {
        Rect        rgrc[3];
        WindowPos*  lppos;
    };

    class qor_pp_module_interface(QOR_WINGUI) NonClientRenderingHandler : public BaseWindowPartHandler
    {
    public:

        NonClientRenderingHandler() = default;
        virtual ~NonClientRenderingHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual long long OnNCCalcSize(Window& window, bool indicateValidClientArea, Rect* proposedWindowRect, NCCalcSizeParams* ncCalcSizeParams);
        virtual bool OnNCPaint(Window& window, unsigned long long wParam);
        virtual long long OnNCHitTest(Window& window, int x, int y, unsigned long long wParam, long long lParam);
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_NCRENDER