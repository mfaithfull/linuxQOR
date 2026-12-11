// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/edit.md

#ifndef QOR_PP_H_WINDOWS_GUI_EDIT
#define QOR_PP_H_WINDOWS_GUI_EDIT

#include "src/platform/os/windows/ui/gui/window.h"

namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) Edit : public Window
    {
    public:
        //Styles
        static const unsigned long SLeft             = 0x0000;
        static const unsigned long SCenter           = 0x0001;
        static const unsigned long SRight            = 0x0002;
        static const unsigned long SMultiline        = 0x0004;
        static const unsigned long SUppercase        = 0x0008;
        static const unsigned long SLowercase        = 0x0010;
        static const unsigned long SPassword         = 0x0020;
        static const unsigned long SAutoVScroll      = 0x0040;
        static const unsigned long SAutoHScroll      = 0x0080;
        static const unsigned long SNoHideSel        = 0x0100;
        static const unsigned long SOEMConvert       = 0x0400;
        static const unsigned long SReadOnly         = 0x0800;
        static const unsigned long SWantReturn       = 0x1000;
        static const unsigned long SNumber           = 0x2000;
        //Notifications
        static const unsigned short NSetFocus        = 0x0100;
        static const unsigned short NKillFocus       = 0x0200;
        static const unsigned short NChange          = 0x0300;
        static const unsigned short NUpdate          = 0x0400;
        static const unsigned short NErrSpace        = 0x0500;
        static const unsigned short NMaxText         = 0x0501;
        static const unsigned short NHScroll         = 0x0601;
        static const unsigned short NVScroll         = 0x0602;
        static const unsigned short NAlignLTR_EC     = 0x0700;
        static const unsigned short NAlignRTL_EC     = 0x0701;
        static const unsigned short NBeforePaste     = 0x0800;
        static const unsigned short NAfterPaste      = 0x0801;

        Edit();        
        Edit(const PrimitiveHandle& h);
        virtual ~Edit() = default;        
    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_EDIT