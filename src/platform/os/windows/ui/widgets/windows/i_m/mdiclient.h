// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/i_m/mdiclient.md

#ifndef QOR_PP_H_WINDOWS_GUI_MDICLIENT
#define QOR_PP_H_WINDOWS_GUI_MDICLIENT

#include "src/platform/os/windows/ui/gui/window.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) MDIClient : public Window
    {
    public:

        //MDIClient Styles
 
        //Notifications
        //static const int NClicked        = 0;

        MDIClient();        
        MDIClient(const PrimitiveHandle& h);
        virtual ~MDIClient() = default;

    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_MDICLIENT