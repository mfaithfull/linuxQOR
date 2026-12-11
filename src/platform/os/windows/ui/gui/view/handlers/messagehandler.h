// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/messagehandler.md

#ifndef QOR_PP_H_WINDOWS_GUI_MESSAGEHANDLER
#define QOR_PP_H_WINDOWS_GUI_MESSAGEHANDLER

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "message.h"
#include "acceleratortable.h"
#include "../../window.h"
//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    struct LUID
    {
        unsigned long LowPart;
        long HighPart;
    };

    struct BSMINFO
    {
        unsigned int  cbSize;
        void* hdesk;
        void*  hwnd;
        LUID  luid;
    };

    typedef void (* SendAsyncProc)(void*, unsigned int, unsigned long long, long long);

    class qor_pp_module_interface(QOR_WINGUI) MessageHandler
    {
    public:

        static const unsigned short PMNoRemove = 0x0000;
        static const unsigned short PMRemove = 0x0001;
        static const unsigned short PMNoYield = 0x0002;
        //static const unsigned int PMQSInput = (QSINPUT << 16));
        //static const unsigned int PMQSPostMessage = ((QSPOSTMESSAGE | QSHOTKEY | QSTIMER) << 16));
        //static const unsigned int PMQSPaint = (QSPAINT << 16));
        //static const unsigned int PMQSSendMessage = (QSSENDMESSAGE << 16));

        MessageHandler();
        MessageHandler(const MessageHandler& src);
        virtual ~MessageHandler() = default;
        MessageHandler& operator = (const MessageHandler& src);

        long BroadcastSystemMessageT(unsigned long dwFlags, unsigned long* lpdwRecipients, unsigned int uiMessage, unsigned long long wParam, long long lParam);
        long BroadcastSystemMessageT(unsigned long dwFlags, unsigned long* lpdwRecipients, unsigned int uiMessage, unsigned long long wParam, long long lParam, BSMINFO* pBSMInfo);
        long long Dispatch(const Message* lpmsg);
        bool GetInputState(void);
        bool Get(Message* lpMsg, void* hwnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax);
        long long GetMessageExtraInfo(void);
        unsigned long GetMessagePos(void);
        long GetMessageTime(void);
        unsigned long GetQueueStatus(unsigned int flags);
        bool InSend(void);
        unsigned long InSendEx();
        bool Peek(Message* lpMsg, void* hwnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax, unsigned int wRemoveMsg);
        bool Post(Window& Wnd, unsigned int Msg, unsigned long long wParam, long long lParam);
        void PostQuit(int nExitCode);
        bool PostToThread(unsigned long idThread, unsigned int Msg, unsigned long long wParam, long long lParam);
        unsigned int RegisterWindowMessageT(const TCHAR* lpString);
        bool Reply(long long lResult);
        bool SendWithCallback(Window& hWnd, unsigned int Msg, unsigned long long wParam, long long lParam, SendAsyncProc lpCallBack, unsigned long long dwData);
        long long SendWithTimeout(Window& hWnd, unsigned int Msg, unsigned long long wParam, long long lParam, unsigned int fuFlags, unsigned int uTimeout, unsigned long long* lpdwResult);
        long long Send(Window& hWnd, unsigned int Msg, unsigned long long wParam, long long lParam);
        bool SendNotify(Window& hWnd, unsigned int Msg, unsigned long long wParam, long long lParam);
        long long SetMessageExtraInfo(long long lParam);
        bool Translate(const Message* lpMsg);
        bool TranslateMDISysAccel(Window& WndClient, Message* lpMsg);
        bool IsWow64(void);
        bool Wait(void);

        virtual int IsIdleMessage(Message* pMsg)  // checks for special messages
        {
            return 0;
        }

        virtual int OnIdle(long lCount) // return TRUE if more idle processing
        {
            return 0;
        }

        virtual bool RouteMessage(void);
        virtual bool RouteMessage(ref_of<AcceleratorTable>::type acceleratorTable);
        virtual int MessageLoop(ref_of<AcceleratorTable>::type acceleratorTable = ref_of<AcceleratorTable>::type());

        virtual void Quit(int nExitCode)
        {
            PostQuit(nExitCode);
        }

    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_MESSAGEHANDLER
