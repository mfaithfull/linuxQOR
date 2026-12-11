// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/s_s/scrollbar.md

#include "src/configuration/configuration.h"

#include "scrollbar.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/ui/gui/view/handlers/base.h"
#include "src/platform/os/windows/ui/gui/view/layout/windowlayoutitem.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;
using namespace qor::platform::win::gui::view;

namespace qor{ namespace platform { namespace win{
    
    ScrollBar::ScrollBar() : Window()
    {                
        SetLayout(new_ref<WindowLayoutItem>(this));
        m_layout->SetMinSize(Size{10,10});//TEMP:
        m_layout->SetMaxSize(Size{500,500});
    }

    ScrollBar::ScrollBar(const PrimitiveHandle& h) : Window(h)
    {
        SetLayout(new_ref<WindowLayoutItem>(this));
        m_layout->SetMinSize(Size{10,10});//TEMP:
        m_layout->SetMaxSize(Size{500,500});
    }

}}}//qor::platform::win
