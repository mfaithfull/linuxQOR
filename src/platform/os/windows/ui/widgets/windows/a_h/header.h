// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/header.md

#ifndef QOR_PP_H_WINDOWS_GUI_HEADER
#define QOR_PP_H_WINDOWS_GUI_HEADER

#include "src/platform/os/windows/ui/gui/window.h"

namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) Header : public Window
    {
    public:

        Header();        
        Header(const PrimitiveHandle& h);
        virtual ~Header() = default;        
    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_HEADER