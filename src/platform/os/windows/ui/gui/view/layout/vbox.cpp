// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/layout/vbox.md

#include "src/configuration/configuration.h"

#include "vbox.h"
#include "../../controllers/windowcontroller.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    VBox::VBox(qor::platform::win::Window* window) : VertcialLayout(), m_window(window)
    {
        m_maxSize = Size{16384, 16384};
    }

}}}}}//qor::platform::win::gui::view
