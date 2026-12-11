// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/perthread.md

#ifndef QOR_PP_H_WINDOWS_GUI_PERTHREAD
#define QOR_PP_H_WINDOWS_GUI_PERTHREAD

#include <map>

#include "src/qor/essentials/objectcontext/anyobject.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/factory/factory.h"
#include "src/qor/memory/instance/instance.h"
#include "src/qor/memory/reference/ref.h"
#include "src/qor/memory/reference/newref.h"
#include "src/qor/memory/instance/threadsingleton.h"

#include "window.h"
#include "controllers/i_m/menu.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"
#include "controllers/i_m/monitor.h"
#include "wglcontext.h"
#include "openglsession.h"
#include "view/handlers/messagehandler.h"

namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINGUI) PerThread final
    {
    public:

        PerThread() = default;
        ~PerThread() = default;

        int Run();

        bool AddWindow(Window* window);
        bool RemoveWindow(Window* window);
        Window* FromHandle(void* hWnd);

        bool AddMenu(Menu* menu);
        bool RemoveMenu(Menu* menu);
        Menu* MenuFromHandle(void* hMenu);

        bool AddDeviceContext(ref_of<DeviceContext>::type dc);
        bool RemoveDeviceContext(ref_of<DeviceContext>::type dc);
        ref_of<DeviceContext>::type DeviceContextFromHandle(void* hDC);

        bool AddMonitor(Monitor* mon);
        bool RemoveMonitor(Monitor* mon);
        Monitor* MonitorFromHandle(void* hMon);

        void SetWindowEnumProc(wndenumproc proc);
        wndenumproc GetWindowEnumProc();

        void SetPropertyEnumProc(propenumproc proc);
        propenumproc GetPropertyEnumProc();

        void SetWindowCreationInProgress(ref_of<Window>::type window);
        ref_of<Window>::type GetWindowCreationInProgress();

        unsigned int NextResourceId();
        bool SetCurrentWGLContext(ref_of<DeviceContext>::type dc, ref_of<WGLContext>::type context);
        bool ClearCurrentWGLContext();
        bool MakeThisWGLContextNotCurrent(WGLContext* context);

        OpenGLSession& OGLSession();

    private:

        ref_of<Window>::type m_inProgress;
        wndenumproc m_windowEnumProc;
        propenumproc m_properrtyEnumProc;
        std::map<void*, Window*> m_windowHandleMap;
        std::map<void*, Menu*> m_menuHandleMap;
        std::map<void*, ref_of<DeviceContext>::type> m_deviceContextHandleMap;
        std::map<void*, Monitor*> m_monitorHandleMap;
        unsigned int m_nextResourceId{100};
        WGLContext* m_currentWGLContext{nullptr};
        OpenGLSession m_openGLSession;
        MessageHandler m_messageHandler;
    };
}}}

namespace qor{ qor_pp_declare_instancer_of(qor::platform::win::PerThread, ThreadSingletonInstancer);}

qor_pp_export extern qor::detail::ThreadInstanceHolder<qor::platform::win::PerThread>* GetCurrentPerThread();

#endif//QOR_PP_H_WINDOWS_GUI_PERTHREAD