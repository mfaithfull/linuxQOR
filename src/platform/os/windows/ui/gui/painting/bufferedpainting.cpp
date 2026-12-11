// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/painting/bufferedpainting.md

#include "src/configuration/configuration.h"

#include "bufferedpainting.h"

#include "src/platform/os/windows/api_layer/uxtheme/uxtheme.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    BufferedPainting::BufferedPainting()
    {
        UXTheme::BufferedPaintInit();
    }

    BufferedPainting::~BufferedPainting()
    {
        UXTheme::BufferedPaintUnInit();
    }

}}}//qor::platform::nswindow
