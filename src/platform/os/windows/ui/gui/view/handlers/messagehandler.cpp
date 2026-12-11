// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/messagehandler.md

#include "src/configuration/configuration.h"

#include "messagehandler.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    MessageHandler::MessageHandler()
    {
    }

    MessageHandler::MessageHandler(const MessageHandler& src)
    {
    }

    MessageHandler& MessageHandler::operator = (const MessageHandler& src)
    {
        return *this;
    }

    bool MessageHandler::RouteMessage()
    {
        Message message;
        if (!Get(&message, 0, 0, 0))
        {
            return false;//Quit message received
        }

        Translate(&message);
        Dispatch(&message);

        return true;
    }

    bool MessageHandler::RouteMessage(ref_of<AcceleratorTable>::type acceleratorTable)
    {
        Message message;
        if (!Get(&message, 0, 0, 0))
        {
            return false;//Quit message received
        }

        Window window(PrimitiveHandle(message.hwnd));
        if(!acceleratorTable->Translate(window, message))
        {
            Translate(&message);
            Dispatch(&message);
        }
        return true;
    }

    int MessageHandler::MessageLoop(ref_of<AcceleratorTable>::type acceleratorTable)
    {
        Message message;
        bool bIdle = true;//For tracking the idle time state
        long lIdleCount = 0;

        //Acquire and dispatch messages until a WM_QUIT message is received.
        do
        {
            //Check to see if we can do idle work
            while (bIdle && !Peek(&message, 0, 0, 0, MessageHandler::PMNoRemove))
            {
                // call OnIdle while in Idle state
                if (!OnIdle(lIdleCount++))
                {
                    bIdle = false;
                }
            }

            //Pump messages while available
            do
            {
                // pump message, but quit on WM_QUIT
                if (!(acceleratorTable.IsNull() ? RouteMessage() : RouteMessage(acceleratorTable)))
                {
                    return 0;
                }

                if (IsIdleMessage(&message))
                {
                    bIdle = true;
                    lIdleCount = 0;
                }

            } while (Peek(&message, 0, 0, 0, MessageHandler::PMNoRemove));

            bIdle = true;
            lIdleCount = 0;

        } while (true);

    }

    long MessageHandler::BroadcastSystemMessageT(unsigned long dwFlags, unsigned long* lpdwRecipients, unsigned int uiMessage, unsigned long long wParam, long long lParam)
    {
        return User32::BroadcastSystemMessageT(dwFlags, lpdwRecipients, uiMessage, wParam, lParam);
    }

    long MessageHandler::BroadcastSystemMessageT(unsigned long dwFlags, unsigned long* lpdwRecipients, unsigned int uiMessage, unsigned long long wParam, long long lParam, BSMINFO* pBSMInfo)
    {
        return User32::BroadcastSystemMessageExT(dwFlags, lpdwRecipients, uiMessage, wParam, lParam, reinterpret_cast<::PBSMINFO>(pBSMInfo));
    }

    long long MessageHandler::Dispatch(const Message* lpmsg)
    {
        return User32::DispatchMessageT(reinterpret_cast<const ::MSG*>(lpmsg));
    }

    bool MessageHandler::GetInputState()
    {
        return User32::GetInputState() ? true : false;
    }

    bool MessageHandler::Get(Message* lpMsg, void* hwnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax)
    {
        return User32::GetMessageT(reinterpret_cast<::LPMSG>(lpMsg), reinterpret_cast<::HWND>(hwnd), wMsgFilterMin, wMsgFilterMax) ? true : false;
    }

    long long MessageHandler::GetMessageExtraInfo()
    {
        return User32::GetMessageExtraInfo();
    }

    unsigned long MessageHandler::GetMessagePos()
    {
        return User32::GetMessagePos();
    }

    long MessageHandler::GetMessageTime()
    {
        return User32::GetMessageTime();
    }

    unsigned long MessageHandler::GetQueueStatus(unsigned int flags)
    {
        return User32::GetQueueStatus(flags);
    }

    bool MessageHandler::InSend()
    {
        return User32::InSendMessage() ? true : false;
    }

    unsigned long MessageHandler::InSendEx()
    {
        return User32::InSendMessageEx();
    }

    bool MessageHandler::Peek(Message* lpMsg, void* hwnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax, unsigned int wRemoveMsg)
    {
        return User32::PeekMessageT(reinterpret_cast<::LPMSG>(lpMsg), reinterpret_cast<::HWND>(hwnd), wMsgFilterMin, wMsgFilterMax, wRemoveMsg) ? true : false;
    }

    bool MessageHandler::Post(Window& wnd, unsigned int Msg, unsigned long long wParam, long long lParam)
    {
        return User32::PostMessageT(reinterpret_cast<::HWND>(wnd.GetHandle().Use()), Msg, wParam, lParam) ? true : false;
    }

    void MessageHandler::PostQuit(int nExitCode)
    {
        User32::PostQuitMessage(nExitCode);
    }

    bool MessageHandler::PostToThread(unsigned long idThread, unsigned int Msg, unsigned long long wParam, long long lParam)
    {
        return User32::PostThreadMessageT(idThread, Msg, wParam, lParam) ? true : false;
    }

    unsigned int MessageHandler::RegisterWindowMessageT(const TCHAR* lpString)
    {
        return User32::RegisterWindowMessageT(lpString);
    }

    bool MessageHandler::Reply(long long lResult)
    {
        return User32::ReplyMessage(lResult) ? true : false;
    }

    bool MessageHandler::SendWithCallback(Window& wnd, unsigned int Msg, unsigned long long wParam, long long lParam, SendAsyncProc lpCallBack, unsigned long long dwData)
    {
        return User32::SendMessageCallbackT(reinterpret_cast<::HWND>(wnd.GetHandle().Use()), Msg, wParam, lParam, reinterpret_cast<::SENDASYNCPROC>(lpCallBack), dwData) ? true : false;
    }

    long long MessageHandler::SendWithTimeout(Window& wnd, unsigned int Msg, unsigned long long wParam, long long lParam, unsigned int fuFlags, unsigned int uTimeout, unsigned long long* lpdwResult)
    {
        return User32::SendMessageTimeoutT(reinterpret_cast<::HWND>(wnd.GetHandle().Use()), Msg, wParam, lParam, fuFlags, uTimeout, lpdwResult);
    }

    long long MessageHandler::Send(Window& wnd, unsigned int Msg, unsigned long long wParam, long long lParam)
    {
        return User32::SendMessageT(reinterpret_cast<::HWND>(wnd.GetHandle().Use()), Msg, wParam, lParam);
    }

    bool MessageHandler::SendNotify(Window& wnd, unsigned int Msg, unsigned long long wParam, long long lParam)
    {
        return User32::SendNotifyMessageT(reinterpret_cast<::HWND>(wnd.GetHandle().Use()), Msg, wParam, lParam) ? true : false;
    }

    long long MessageHandler::SetMessageExtraInfo(long long lParam)
    {
        return User32::SetMessageExtraInfo(lParam);
    }

    bool MessageHandler::Translate(const Message* lpMsg)
    {
        return User32::TranslateMessage(reinterpret_cast<const ::MSG*>(lpMsg)) ? true : false;
    }

    bool MessageHandler::TranslateMDISysAccel(Window& wndClient, Message* lpMsg)
    {
        return User32::TranslateMDISysAccel(reinterpret_cast<::HWND>(wndClient.GetHandle().Use()), reinterpret_cast<::LPMSG>(lpMsg)) ? true : false;
    }

    bool MessageHandler::IsWow64()
    {
        return User32::IsWow64Message() ? true : false;
    }

    bool MessageHandler::Wait()
    {
        return User32::WaitMessage() ? true : false;
    }

}}}//qor::platform::win