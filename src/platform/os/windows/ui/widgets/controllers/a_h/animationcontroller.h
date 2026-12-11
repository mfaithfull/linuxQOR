// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/controllers/a_h/animationcontroller.md

#ifndef QOR_PP_H_WINDOWS_GUI_CONTROLLERS_ANIMATION
#define QOR_PP_H_WINDOWS_GUI_CONTROLLERS_ANIMATION

#include "src/platform/os/windows/ui/gui/controllers/windowcontroller.h"
#include "src/platform/os/windows/ui/widgets/windows/a_h/animation.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/cursor.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/icon.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) AnimationController : public WindowController
    {
    public:

        AnimationController();        
        AnimationController(ref_of<Animation>::type animation);
        virtual ~AnimationController() = default;
        virtual unsigned short GetId() const;
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_CONTROLLERS_ANIMATION