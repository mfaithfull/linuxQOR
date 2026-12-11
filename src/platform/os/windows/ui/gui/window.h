// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/window.md

#ifndef QOR_PP_H_WINDOWS_GUI_WINDOW
#define QOR_PP_H_WINDOWS_GUI_WINDOW

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/common/constants.h"
#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "controllers/i_m/menu.h"
#include "view/handlers/message.h"
#include "view/handlers/acceleratortable.h"
#include "view/handlers/abstractwindowhandler.h"
#include "src/platform/os/windows/common/drawing/rect.h"
#include "view/layout/layout.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    typedef int (__stdcall* PropEnumProc)(void*, const TCHAR*, void*);
    typedef int (__stdcall* PropEnumProcEx)(void*, TCHAR*, void*, unsigned long long);

    class qor_pp_module_interface(QOR_WINGUI) WindowController;

    class qor_pp_module_interface(QOR_WINGUI) Window
    {
    public:

        Window();
        Window( const TCHAR* className, const TCHAR* windowName, unsigned long style, unsigned long exStyle, int x, int y, int width, int height, Window* parent, const Menu& menu, const PrimitiveHandle& hInstance, void* param);
        Window(const PrimitiveHandle& h);
        virtual ~Window()= default;

        const Handle& GetHandle() const;
        void SetHandle(const PrimitiveHandle& h);

        void SetHandler(qor::ref_of<qor::platform::win::gui::view::AbstractWindowHandler>::type handler);
        qor::ref_of<qor::platform::win::gui::view::AbstractWindowHandler>::type GetHandler();

        void SetLayout(qor::ref_of<qor::platform::win::gui::view::LayoutItem>::type layout);
        qor::ref_of<qor::platform::win::gui::view::LayoutItem>::type GetLayout();

        long long DefWindowProcT(unsigned int msg, unsigned long long wparam, long long lparam);

        decltype([](unsigned int msg, unsigned long long wParam, long long lParam)->long long{
            return 0;
        }) m_messageProc;

        WindowController* GetController();
        void SetController(WindowController* controller);

    protected:

        Handle m_handle;

        qor::ref_of<qor::platform::win::gui::view::AbstractWindowHandler>::type m_handler;
        qor::ref_of<qor::platform::win::gui::view::LayoutItem>::type m_layout;

    private:
        WindowController* m_controller{nullptr};
    };

    typedef bool (* wndenumproc)(Window*, long long);
    typedef bool (* propenumproc)(Window*, const TCHAR*, void*);

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_WINDOW