// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/comboboxex.md

#ifndef QOR_PP_H_WINDOWS_GUI_COMBOBOXEX
#define QOR_PP_H_WINDOWS_GUI_COMBOBOXEX

#include "src/platform/os/windows/ui/gui/window.h"

namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) ComboBoxEx : public Window
    {
    public:
        //Styles
        //static const unsigned long SLeft             = 0x0000;

        //Notifications
        //static const unsigned short NSetFocus        = 0x0100;

        ComboBoxEx();        
        ComboBoxEx(const PrimitiveHandle& h);
        virtual ~ComboBoxEx() = default;        
    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_COMBOBOXEX