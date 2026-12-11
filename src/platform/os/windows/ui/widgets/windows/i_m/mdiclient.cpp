// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/i_m/mdiclient.md

#include "src/configuration/configuration.h"

#include "mdiclient.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/ui/gui/view/handlers/base.h"
#include "src/platform/os/windows/ui/gui/view/layout/vbox.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;
using namespace qor::platform::win::gui::view;

namespace qor{ namespace platform { namespace win{
    
    MDIClient::MDIClient() : Window()
    {                
        SetLayout(new_ref<VBox>(this));
        m_layout->SetMinSize(Size{64,64});//TEMP:
        m_layout->SetMaxSize(Size{16384,16384});
    }

    MDIClient::MDIClient(const PrimitiveHandle& h) : Window(h)
    {
        SetLayout(new_ref<VBox>(this));
        m_layout->SetMinSize(Size{64,64});//TEMP:
        m_layout->SetMaxSize(Size{16384,16384});
    }

}}}//qor::platform::win
