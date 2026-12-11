// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/s_s/scrollbar.md

#ifndef QOR_PP_H_WINDOWS_GUI_SCROLLBAR
#define QOR_PP_H_WINDOWS_GUI_SCROLLBAR

#include "src/platform/os/windows/ui/gui/window.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) ScrollBar : public Window
    {
    public:

        //ScrollBar Control Styles
 
        //Notifications
        //static const int NClicked        = 0;

        static const unsigned int EnableBoth =    0x0000;
        static const unsigned int DisableBoth =   0x0003;
        static const unsigned int DisableLeft =   0x0001;
        static const unsigned int DisableRight =  0x0002;
        static const unsigned int DisableUp =     0x0001;
        static const unsigned int DisableDown =   0x0002;
        static const unsigned int DisableLeftUp = DisableLeft;
        static const unsigned int DiableRightDown=DisableRight;

        ScrollBar();        
        ScrollBar(const PrimitiveHandle& h);
        virtual ~ScrollBar() = default;

    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_SCROLLBAR