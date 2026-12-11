// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/animation.md

#ifndef QOR_PP_H_WINDOWS_GUI_ANIMATION
#define QOR_PP_H_WINDOWS_GUI_ANIMATION

#include "src/platform/os/windows/ui/gui/window.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) Animation : public Window
    {
    public:

        //Notifications
        //static const int NClicked        = 0;

        Animation();        
        Animation(const PrimitiveHandle& h);
        virtual ~Animation() = default;

    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_ANIMATION