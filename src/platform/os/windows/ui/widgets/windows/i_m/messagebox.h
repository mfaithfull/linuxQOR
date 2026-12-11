// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/i_m/messagebox.md

#ifndef QOR_PP_H_WINDOWS_GUI_MESSAGEBOX
#define QOR_PP_H_WINDOWS_GUI_MESSAGEBOX

#include "src/platform/os/windows/ui/gui/window.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    constexpr unsigned long MBOK                       = 0x00000000;
    constexpr unsigned long MBOKCANCEL                 = 0x00000001;
    constexpr unsigned long MBABORTRETRYIGNORE         = 0x00000002;
    constexpr unsigned long MBYESNOCANCEL              = 0x00000003;
    constexpr unsigned long MBYESNO                    = 0x00000004;
    constexpr unsigned long MBRETRYCANCEL              = 0x00000005;
    constexpr unsigned long MBCANCELTRYCONTINUE        = 0x00000006;
    constexpr unsigned long MBICONHAND                 = 0x00000010;
    constexpr unsigned long MBICONQUESTION             = 0x00000020;
    constexpr unsigned long MBICONEXCLAMATION          = 0x00000030;
    constexpr unsigned long MBICONASTERISK             = 0x00000040;
    constexpr unsigned long MBUSERICON                 = 0x00000080;
    constexpr unsigned long MBICONWARNING              = MBICONEXCLAMATION;
    constexpr unsigned long MBICONERROR                = MBICONHAND;
    constexpr unsigned long MBICONINFORMATION          = MBICONASTERISK;
    constexpr unsigned long MBICONSTOP                 = MBICONHAND;
    constexpr unsigned long MBDEFBUTTON1               = 0x00000000;
    constexpr unsigned long MBDEFBUTTON2               = 0x00000100;
    constexpr unsigned long MBDEFBUTTON3               = 0x00000200;
    constexpr unsigned long MBDEFBUTTON4               = 0x00000300;
    constexpr unsigned long MBAPPLMODAL                = 0x00000000;
    constexpr unsigned long MBSYSTEMMODAL              = 0x00001000;
    constexpr unsigned long MBTASKMODAL                = 0x00002000;
    constexpr unsigned long MBHELP                     = 0x00004000; // Help Button
    constexpr unsigned long MBNOFOCUS                  = 0x00008000;
    constexpr unsigned long MBSETFOREGROUND            = 0x00010000;
    constexpr unsigned long MBDEFAULT_DESKTOP_ONLY     = 0x00020000;
    constexpr unsigned long MBTOPMOST                  = 0x00040000;
    constexpr unsigned long MBRIGHT                    = 0x00080000;
    constexpr unsigned long MBRTLREADING               = 0x00100000;
    constexpr unsigned long MBSERVICE_NOTIFICATION     = 0x00200000;
    constexpr unsigned long MBSERVICE_NOTIFICATION_NT3X= 0x00040000;
    constexpr unsigned long MBTYPEMASK                 = 0x0000000F;
    constexpr unsigned long MBICONMASK                 = 0x000000F0;
    constexpr unsigned long MBDEFMASK                  = 0x00000F00;
    constexpr unsigned long MBMODEMASK                 = 0x00003000;
    constexpr unsigned long MBMISCMASK                 = 0x0000C000;

    typedef void (qor_pp_compiler_stdcallconvention *MsgBoxCallback)(HelpInfo* helpInfo);

    struct MsgBoxParams
    {
        unsigned int        cbSize{sizeof(MsgBoxParams)};
        void*               hwndOwner;
        void*               hInstance;
        const TCHAR*        lpszText;
        const TCHAR*        lpszCaption;
        unsigned long       dwStyle;
        const TCHAR*        lpszIcon;
        unsigned long long  dwContextHelpId;
        MsgBoxCallback      lpfnMsgBoxCallback;
        unsigned long       dwLanguageId;
    };

    class qor_pp_module_interface(QOR_WINWIDGETS) MessageBox
    {
    public:

        MessageBox(ref_of<Window>::type window, const tstring& text, const tstring& caption, unsigned int type, unsigned long milliseconds = 0);
        MessageBox(MsgBoxParams& params);

        int Result();

    private:

        int m_result{0};
    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_MESSAGEBOX