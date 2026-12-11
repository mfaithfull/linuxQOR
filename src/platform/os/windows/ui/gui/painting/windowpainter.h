// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/painting/windowpainter.md

#ifndef QOR_PP_H_WINDOWS_GUI_PAINTING_PAINTER
#define QOR_PP_H_WINDOWS_GUI_PAINTING_PAINTER

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/common/structures.h"

//Painter to paint a window, either for WM_PAINT handling or for Frame painting before UpdateLayeredWindow
//This will need to take into account style and maybe layout information
//May need to be retargetable to a bitmap or other surface.

namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINGUI) Window;
    class qor_pp_module_interface(QOR_WINGUI) DeviceContext;

    class qor_pp_module_interface(QOR_WINGUI) Painter
    {
    public:
        Painter();
        virtual ~Painter();

    };

}}}//qor::platform::nswindow

#endif//QOR_PP_H_WINDOWS_GUI_PAINTING_PAINTER