// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED

#include "base.h"
#include "rendered/nc.h"
#include "rendered/ncrender.h"
#include "rendered/rendering.h"
#include "rendered/iconized.h"
#include "rendered/font.h"
#include "rendered/cursor.h"
#include "rendered/dwm.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) RenderedWindowHandler : public BaseWindowHandler
    {
    public:

        RenderedWindowHandler() = default;
        virtual ~RenderedWindowHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        bool HandleMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        ref_of< NonClientHandler >::type m_nonClient;
        ref_of< NonClientRenderingHandler >::type m_ncRendering;
        ref_of< RenderingHandler >::type m_rendering;
        ref_of< IconizedHandler >::type m_iconized;
        ref_of< FontHandler >::type m_font;
        ref_of< CursorHandler >::type m_cursor;
        ref_of< DesktopWindowManagerHandler >::type m_dwm;

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED