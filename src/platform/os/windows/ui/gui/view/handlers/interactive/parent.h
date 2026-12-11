// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/parent.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_PARENT
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_PARENT

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "../parts/part.h"
#include "winctrlparent.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) ParentHandler : public BaseWindowPartHandler
    {
    public:

        ParentHandler() = default;
        virtual ~ParentHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        bool HandleMessage(Window& window, long long& lResult, unsigned int uMsg, unsigned long long wParam, long long lParam);

        virtual bool OnParentNotify(Window& window, unsigned short wEvent, unsigned short wID, long long lParam);
        virtual long OnNotify(Window& window, unsigned long long wParam, NotificationMessageHeader* pHdr);
        virtual long OnNotifyFormat(Window& window, Window& wndFrom, long long Command);
        virtual bool OnChildCreate(Window& window, unsigned short wID, Window& child);
        virtual bool OnChildDestroy(Window& window, unsigned short wID, Window& child);
        virtual bool OnChildLButtonDown(Window& window, unsigned short wXPos, unsigned short wYPos);
        virtual bool OnChildMButtonDown(Window& window, unsigned short wXPos, unsigned short wYPos);
        virtual bool OnChildRButtonDown(Window& window, unsigned short wXPos, unsigned short wYPos);
        virtual bool OnChildXButtonDown(Window& window, unsigned short wID, unsigned short wXPos, unsigned short wYPos);

        ref_of< WinCtrlParentHandler >::type m_winCtrlParent;

    };


}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE_PARENT