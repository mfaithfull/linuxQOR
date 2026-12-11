// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/clipboard.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_CLIPBOARD
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_CLIPBOARD

#include "../parts/part.h"
#include "src/platform/os/windows/common/structures.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) ClipboardHandler : public BaseWindowPartHandler
    {
    public:

        ClipboardHandler() = default;
        virtual ~ClipboardHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        virtual bool OnRenderFormat(Window& window, unsigned long long ID);
        virtual bool OnRenderAllFormats(Window& window);
        virtual bool OnDestroyData(Window& window);
        virtual bool OnPaintClipboard(Window& window, Window& viewer, PaintStruct* pPaintStruct);
        virtual bool OnSizeClipboard(Window& window, Window& viewer, Rect* pRect);
        virtual bool OnAskCBFormatName(Window& window, char* pszBuffer, unsigned long long CharCount);
        virtual bool OnVSCrollClipboard(Window& window, Window& viewer, unsigned short wEvent, unsigned short wPos);
        virtual bool OnHScrollClipboard(Window& window, Window& viewer, unsigned short wEvent, unsigned short wPos);

    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_CLIPBOARD