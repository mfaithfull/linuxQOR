// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/combobox.md

#ifndef QOR_PP_H_WINDOWS_GUI_COMBOBOX
#define QOR_PP_H_WINDOWS_GUI_COMBOBOX

#include "src/platform/os/windows/ui/gui/window.h"

namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) ComboBox : public Window
    {
    public:
        //Styles
        //static const unsigned long SLeft             = 0x0000;

        //Notifications
        //static const unsigned short NSetFocus        = 0x0100;

        ComboBox();        
        ComboBox(const PrimitiveHandle& h);
        virtual ~ComboBox() = default;        
    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_COMBOBOX