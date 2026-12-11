// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/painting/paintsession.md

#ifndef QOR_PP_H_WINDOWS_GUI_PAINTING_SESSION
#define QOR_PP_H_WINDOWS_GUI_PAINTING_SESSION

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/common/structures.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINGUI) Window;
    class qor_pp_module_interface(QOR_WINGUI) DeviceContext;

    class qor_pp_module_interface(QOR_WINGUI) PaintSession
    {
    public:
        PaintSession(Window* window);
        virtual ~PaintSession();

        Window* GetWindow();
        ref_of<DeviceContext>::type GetDC();

    private:

        ref_of<DeviceContext>::type m_dc;
        Window* m_window;
        PaintStruct m_paint;
    };

}}}//qor::platform::nswindow

#endif//QOR_PP_H_WINDOWS_GUI_PAINTING_SESSION