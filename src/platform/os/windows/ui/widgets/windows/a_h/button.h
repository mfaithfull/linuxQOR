// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/button.md

#ifndef QOR_PP_H_WINDOWS_GUI_BUTTON
#define QOR_PP_H_WINDOWS_GUI_BUTTON

#include "src/platform/os/windows/ui/gui/window.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    //Button Control Styles
 
    constexpr unsigned long BSPUSHBUTTON       = 0x00000000;
    constexpr unsigned long BSDEFPUSHBUTTON    = 0x00000001;
    constexpr unsigned long BSCHECKBOX         = 0x00000002;
    constexpr unsigned long BSAUTOCHECKBOX     = 0x00000003;
    constexpr unsigned long BSRADIOBUTTON      = 0x00000004;
    constexpr unsigned long BS3STATE           = 0x00000005;
    constexpr unsigned long BSAUTO3STATE       = 0x00000006;
    constexpr unsigned long BSGROUPBOX         = 0x00000007;
    constexpr unsigned long BSUSERBUTTON       = 0x00000008;
    constexpr unsigned long BSAUTORADIOBUTTON  = 0x00000009;
    constexpr unsigned long BSPUSHBOX          = 0x0000000A;
    constexpr unsigned long BSOWNERDRAW        = 0x0000000B;
    constexpr unsigned long BSTYPEMASK         = 0x0000000F;
    constexpr unsigned long BSLEFTTEXT         = 0x00000020;
    constexpr unsigned long BSTEXT             = 0x00000000;
    constexpr unsigned long BSICON             = 0x00000040;
    constexpr unsigned long BSBITMAP           = 0x00000080;
    constexpr unsigned long BSLEFT             = 0x00000100;
    constexpr unsigned long BSRIGHT            = 0x00000200;
    constexpr unsigned long BSCENTER           = 0x00000300;
    constexpr unsigned long BSTOP              = 0x00000400;
    constexpr unsigned long BSBOTTOM           = 0x00000800;
    constexpr unsigned long BSVCENTER          = 0x00000C00;
    constexpr unsigned long BSPUSHLIKE         = 0x00001000;
    constexpr unsigned long BSMULTILINE        = 0x00002000;
    constexpr unsigned long BSNOTIFY           = 0x00004000;
    constexpr unsigned long BSFLAT             = 0x00008000;
    constexpr unsigned long BSRIGHTBUTTON      = BSLEFTTEXT;

    class qor_pp_module_interface(QOR_WINWIDGETS) Button : public Window
    {
    public:

        //Notifications
        static const int NClicked        = 0;
        static const int NPaint          = 1;
        static const int NHilite         = 2;
        static const int NUnhilite       = 3;
        static const int NDisable        = 4;
        static const int NDblClicked     = 5;
        static const int NPushed         = NHilite;
        static const int NUnpushed       = NUnhilite;
        static const int NSetFocus       = 6;
        static const int NKillFocus      = 7;

        Button();        
        Button(const PrimitiveHandle& h);
        virtual ~Button() = default;

    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_BUTTON