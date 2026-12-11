// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/help.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_HELP
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_HELP

#include "../parts/part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    struct HelpInfo             /* Structure pointed to by lParam of WM_HELP */
    {
        unsigned int        cbSize;             /* Size in bytes of this struct  */
        int                 iContextType;       /* Either HELPINFO_WINDOW or HELPINFO_MENUITEM */
        int                 iCtrlId;            /* Control Id or a Menu item Id. */
        void*               hItemHandle;        /* hWnd of control or hMenu.     */
        unsigned long long  dwContextId;        /* Context Id associated with this item */
        Point               MousePos;           /* Mouse Position in screen co-ordinates */
    };

    class qor_pp_module_interface(QOR_WINGUI) HelpHandler : public BaseWindowPartHandler
    {
    public:

        HelpHandler() = default;
        virtual ~HelpHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        virtual bool OnHelp(Window& window, HelpInfo& helpInfo);
    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_HELP