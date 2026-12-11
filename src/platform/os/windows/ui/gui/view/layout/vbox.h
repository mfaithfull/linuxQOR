// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/layout/vbox.md

#ifndef QOR_PP_H_WINDOWS_GUI_VBOX
#define QOR_PP_H_WINDOWS_GUI_VBOX

#include "layout.h"
#include "../../window.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) VBox : public VertcialLayout
    {
    public:

        VBox(qor::platform::win::Window*);
        virtual ~VBox() = default;

    protected:

         qor::platform::win::Window* m_window;
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VBOX
