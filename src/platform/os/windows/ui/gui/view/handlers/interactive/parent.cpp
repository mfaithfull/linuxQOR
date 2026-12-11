// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive/parent.md

#include "src/configuration/configuration.h"

#include "parent.h"
#include "../../messages.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    bool ParentHandler::ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam)
    {
        if(ProcessHook(window, lResult, msg, wParam, lParam))
        {
            return true;
        }

        return /*TODO: WinCtrlParent().ProcessMessage(Window, lResult, uMsg, wParam, lParam) ||*/
            HandleMessage(window, lResult, msg, wParam, lParam);
    }

    bool ParentHandler::HandleMessage(Window& window, long long& lResult, unsigned int uMsg, unsigned long long wParam, long long lParam)
    {
        switch (uMsg)
        {
            case wmParentNotify:
            {
                unsigned short wEvent = LoWord(wParam);
                unsigned short wID = HiWord(wParam);
                if(OnParentNotify(window, wEvent, wID, lParam))
                {
                    lResult = 0;
                }
                else
                {
                    lResult = window.DefWindowProcT(uMsg, wParam, lParam);
                }
                return true;
            }
            case wmNotifyFormat:
            {
                Window fromWindow(PrimitiveHandle((void*)(wParam)));
                lResult = OnNotifyFormat(window, fromWindow, lParam);
                return true;
            }
            case wmNotify:
            {
                NotificationMessageHeader* pHdr = reinterpret_cast<NotificationMessageHeader*>(lParam);
                lResult = OnNotify(window, wParam, pHdr);
                return true;
            }
        }

        return false;
    }

    bool ParentHandler::OnParentNotify(Window& window, unsigned short wEvent, unsigned short wID, long long lParam)
    {
        switch (wEvent)
        {
            case wmCreate:
            {
                Window child(PrimitiveHandle((void*)(lParam)));
                return OnChildCreate(window, wID, child);
            }
            case wmDestroy:
            {
                Window child(PrimitiveHandle((void*)(lParam)));
                return OnChildDestroy(window, wID, child);
            }
            case wmLButtonDown:
            {
                unsigned short wXPos = LoWord(lParam);
                unsigned short wYPos = HiWord(lParam);
                return OnChildLButtonDown(window, wXPos, wYPos);
            }
            case wmMButtonDown:
            {
                unsigned short wXPos = LoWord(lParam);
                unsigned short wYPos = HiWord(lParam);
                return OnChildMButtonDown(window, wXPos, wYPos);
            }
            case wmRButtonDown:
            {
                unsigned short wXPos = LoWord(lParam);
                unsigned short wYPos = HiWord(lParam);
                return OnChildRButtonDown(window, wXPos, wYPos);
            }
            case wmXButtonDown:
            {
                unsigned short wXPos = LoWord(lParam);
                unsigned short wYPos = HiWord(lParam);
                return OnChildXButtonDown(window, wID, wXPos, wYPos);
            }
        }
        return false;
    }

    long ParentHandler::OnNotify(Window& window, unsigned long long wParam, NotificationMessageHeader* pHdr)
    {
        long lResult = 0;
        if (pHdr != 0)
        {
            Window child(PrimitiveHandle(pHdr->m_phWindowFrom));

            //lResult = child->OnNotify(pHdr);
        }
        return lResult;
    }

    long ParentHandler::OnNotifyFormat(Window& window, Window& wndFrom, long long Command)
    {
			long lResult = 0;
#if qor_pp_unicode
			lResult = nfrUnicode;
#else
			lResult = nfrANSI;
#endif
			return lResult;

    }

    bool ParentHandler::OnChildCreate(Window& window, unsigned short wID, Window& child)
    {
        return false;
    }

    bool ParentHandler::OnChildDestroy(Window& window, unsigned short wID, Window& child)
    {
        return false;
    }

    bool ParentHandler::OnChildLButtonDown(Window& window, unsigned short wXPos, unsigned short wYPos)
    {
        return false;
    }

    bool ParentHandler::OnChildMButtonDown(Window& window, unsigned short wXPos, unsigned short wYPos)
    {
        return false;
    }

    bool ParentHandler::OnChildRButtonDown(Window& window, unsigned short wXPos, unsigned short wYPos)
    {
        return false;
    }

    bool ParentHandler::OnChildXButtonDown(Window& window, unsigned short wID, unsigned short wXPos, unsigned short wYPos)
    {
        return false;
    }

}}}}}//qor::platform::win::gui::view
