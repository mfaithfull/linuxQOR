// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/flatscrollbar.md

#ifndef QOR_PP_H_WINDOWS_GUI_FLATSCROLLBAR
#define QOR_PP_H_WINDOWS_GUI_FLATSCROLLBAR

#include "src/platform/os/windows/ui/gui/window.h"

namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) FlatScrollBar : public Window
    {
    public:

        FlatScrollBar();        
        FlatScrollBar(const PrimitiveHandle& h);
        virtual ~FlatScrollBar() = default;        
    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_FLATSCROLLBAR