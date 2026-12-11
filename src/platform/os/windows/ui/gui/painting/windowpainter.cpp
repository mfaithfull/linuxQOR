// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/painting/windowpainter.md

#include "src/configuration/configuration.h"

#include "windowpainter.h"
#include "../window.h"
#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"
#include "../perthread.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    Painter::Painter()
    {
        auto perThread = new_ref<PerThread>();
    }

    Painter::~Painter()
    {
    }

}}}//qor::platform::nswindow
