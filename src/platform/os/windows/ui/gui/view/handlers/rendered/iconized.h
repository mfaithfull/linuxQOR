// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/iconized.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_ICONIZED
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_ICONIZED

#include "../parts/part.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/icon.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) IconizedHandler : public BaseWindowPartHandler
    {
    public:

        IconizedHandler() = default;
        virtual ~IconizedHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool OnQueryOpen(Window& window);
        virtual PrimitiveHandle OnQueryDragIcon(Window& window);

    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_ICONIZED