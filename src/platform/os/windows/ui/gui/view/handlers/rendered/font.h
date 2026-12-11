// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/font.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_FONT
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_FONT

#include "../parts/part.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/font.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) FontHandler : public BaseWindowPartHandler
    {
    public:

        FontHandler() = default;
        virtual ~FontHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
		virtual void OnSetFont(Window& window, Font font, bool bRedraw);
    	virtual PrimitiveHandle OnGetFont(Window& window);

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_FONT