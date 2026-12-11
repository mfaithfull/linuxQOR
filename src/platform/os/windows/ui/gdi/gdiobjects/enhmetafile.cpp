// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gdi/gdiobjects/enhmetafile.md

#include "src/configuration/configuration.h"

#include "enhmetafile.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    EnhancedMetaFile::EnhancedMetaFile(const PrimitiveHandle& h, bool own) : GDIObject(h,OEnhMetaFile,own)
    {
    }

}}}//qor::platform::win
