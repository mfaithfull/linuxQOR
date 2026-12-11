// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/datetimepicker.md

#include "src/configuration/configuration.h"

#include "datetimepicker.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/ui/gui/view/handlers/base.h"
#include "src/platform/os/windows/ui/gui/view/layout/windowlayoutitem.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;
using namespace qor::platform::win::gui::view;

namespace qor{ namespace platform { namespace win{
    
    DateTimePicker::DateTimePicker() : Window()
    {        
        SetLayout(new_ref<WindowLayoutItem>(this));
        m_layout->SetMinSize(Size{300,10});//TEMP:
        m_layout->SetMaxSize(Size{500,500});
    }

    DateTimePicker::DateTimePicker(const PrimitiveHandle& h) : Window(h)
    {
        SetLayout(new_ref<WindowLayoutItem>(this));
        m_layout->SetMinSize(Size{300,10});//TEMP:
        m_layout->SetMaxSize(Size{500,500});
    }

}}}//qor::platform::win
