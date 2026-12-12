// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/messagehandler.md

#include "src/configuration/configuration.h"

#include <system_error>

#include "messagehandler.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    MessageHandler::MessageHandler()
    {
        m_stopEvent = Handle(Kernel32::CreateEventEx(nullptr, nullptr, 0, DELETE | READ_CONTROL | SYNCHRONIZE));
        m_waitHandles.push_back(m_stopEvent.Use());
    }

    MessageHandler::~MessageHandler()
    {
        Kernel32::CloseHandle(m_waitHandles[0]);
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
        return MessageLoop(acceleratorTable, 1000);
    }

    int MessageHandler::MessageLoop(ref_of<AcceleratorTable>::type acceleratorTable, unsigned long dwTimeout)
    {
        Message message;
        long lIdleCount = 0;

        do
        {
            switch(WaitForWake(dwTimeout))
            {
            case WaitResultTimeout:
                OnIdle(lIdleCount++);
                break;
            case WaitResultStop:
                return 0;
            case WaitResultMessages:
                if(Peek(&message, 0, 0, 0, MessageHandler::PMNoRemove))
                {
                    if (!(acceleratorTable.IsNull() ? RouteMessage() : RouteMessage(acceleratorTable)))
                    {
                        return 0;
                    }
                    if (IsIdleMessage(&message))
                    {
                        lIdleCount = 0;
                    }
                }
                break;
            case WaitResultHandle:
            default:
                break;
            }
        } while (true);
    }

    MessageHandler::WaitResult MessageHandler::WaitForWake(unsigned long dwTimeout)
    {
        void* firedHandle = nullptr;
        std::vector<HANDLE> handles;
        {
            std::lock_guard<std::mutex> lock(m_waitMutex);
            handles.reserve(m_waitHandles.size());
            for (void* handle : m_waitHandles)
            {
                handles.push_back(reinterpret_cast<HANDLE>(handle));
            }
        }

        const unsigned long count = static_cast<unsigned long>(handles.size());
        const unsigned long result = User32::MsgWaitForMultipleObjectsEx(count, handles.data(), dwTimeout, QS_ALLINPUT, 0);

        if (result == WAIT_OBJECT_0 + count)
        {
            return WaitResultMessages;
        }

        if (result >= WAIT_OBJECT_0 && result < WAIT_OBJECT_0 + count)
        {
            firedHandle = handles[result - WAIT_OBJECT_0];
            if (firedHandle == m_stopEvent.Use())
            {
                return WaitResultStop;
            }
            std::function<void(void)> callback;
            {
                std::lock_guard<std::mutex> lock(m_waitMutex);
                auto it = m_waitCallbacks.find(firedHandle);
                if (it != m_waitCallbacks.end())
                {
                    callback = it->second;
                }
            }
            if (callback)
            {
                callback();
            }
            return WaitResultHandle;
        }

        return WaitResultTimeout;
    }

    void MessageHandler::Stop()
    {
        ::SetEvent(m_stopEvent.Use());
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