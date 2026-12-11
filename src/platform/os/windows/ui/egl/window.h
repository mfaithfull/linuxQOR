// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/egl/window.md

#ifndef QOR_PP_H_WINDOWS_EGL_WINDOW
#define QOR_PP_H_WINDOWS_EGL_WINDOW

#include "src/components/ui/egl/window.h"
#include "src/components/ui/egl/context.h"

#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/ui/gui/window.h"
#include "src/platform/os/windows/ui/widgets/factories/windowclassregistration.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/icon.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/cursor.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/brush.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class EglWindowClass : public WindowClass
    {
    public:

        static long long EglWindowProc(void* window, unsigned int msg, unsigned long long wparam, long long lparam);

        EglWindowClass(void* instance) : WindowClass(), m_instance(instance),
            m_icon(m_instance, _TXT("")),
            m_cursor(NULL, _TXT("")),
            m_backgroundBrush(1)
        {
            SetStyle( 0x0002 | 0x0001 );
            SetMessageFunction((messageFunc)EglWindowProc);
            SetInstance(m_instance);
            SetIcon(m_icon);
            SetSmallIcon(m_icon);
            SetCursor(m_cursor);
            SetBackgroundBrush(m_backgroundBrush);
            SetName(className);
            SetMenuName((const TCHAR*)0);
        }

        virtual ~EglWindowClass() = default;
        
    private:

        const TCHAR* className = qor_pp_text("EGL_WINDOW");

        void* m_instance;
        qor::platform::win::Icon m_icon;
        qor::platform::win::Cursor m_cursor;
        qor::platform::win::Brush m_backgroundBrush;
        qor::platform::win::Menu m_menu;
    };

    class EglWindowRegistration
    {
    public:
        EglWindowRegistration(void* instance) : m_class(instance)
        {
            m_reg = new WindowClassRegistration(m_class);
        }

        virtual ~EglWindowRegistration()
        {
            delete m_reg;
        }

        EglWindowClass& GetWindowClass()
        {
            return m_class;
        }

    private:
        WindowClassRegistration* m_reg;
        EglWindowClass m_class;
    };

    class qor_pp_module_interface(QOR_WINEGL) EglWindow : public qor::components::EGLWindow
    {
    public:

        EglWindow(const std::string& title, int width, int height);
        EglWindow(ref_of<qor::components::EGLDisplay>::type display, ref_of<qor::components::EGLContext>::type context,
        const std::string& title, int width, int height);
        virtual ~EglWindow();

        virtual void* GetNativeDisplay();
        virtual void* GetNativeWindow();

    private:

        Window* m_window;
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_EGL_WINDOW