// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/layout/windowlayoutitem.md

#include "src/configuration/configuration.h"

#include "windowlayoutitem.h"
#include "../../controllers/windowcontroller.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    WindowLayoutItem::WindowLayoutItem(qor::platform::win::Window* window) : LayoutItem(), m_window(window)
    {
        m_maxSize = Size{16384, 16384};
    }

    void WindowLayoutItem::Place(Size position, Size extent)
    {
        if(m_window && m_window->GetController())
        {
            m_window->GetController()->SetPos(nullptr, position.m_x, position.m_y, extent.m_x, extent.m_y, 0);
        }
    }

}}}}}//qor::platform::win::gui::view
