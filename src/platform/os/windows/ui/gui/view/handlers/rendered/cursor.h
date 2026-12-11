// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/rendered/cursor.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_CURSOR
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_CURSOR

#include "../parts/part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) CursorHandler : public BaseWindowPartHandler
    {
    public:

        CursorHandler();
        virtual ~CursorHandler() = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool OnSetCursor(Window& window, Window& wndOver, unsigned short hitTestCode, unsigned short mouseMsgId);
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_RENDERED_CURSOR