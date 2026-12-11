// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/a_h/animation.md

#include "src/configuration/configuration.h"

#include "animation.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/ui/gui/view/handlers/base.h"
#include "src/platform/os/windows/ui/gui/view/layout/windowlayoutitem.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;
using namespace qor::platform::win::gui::view;

namespace qor{ namespace platform { namespace win{
    
    Animation::Animation() : Window()
    {
        SetLayout(new_ref<WindowLayoutItem>(this));
        m_layout->SetMinSize(Size{100,100});//TEMP:
    }

    Animation::Animation(const PrimitiveHandle& h) : Window(h)
    {
        SetLayout(new_ref<WindowLayoutItem>(this));
        m_layout->SetMinSize(Size{100,100});//TEMP:
    }

}}}//qor::platform::win
