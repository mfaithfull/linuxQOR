// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/wglcontext.md

#include "src/configuration/configuration.h"

#include "wglcontext.h"
#include "perthread.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/api_layer/gdi/gdi32.h"
#include "src/platform/os/windows/api_layer/opengl/opengl.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    WGLContext::WGLContext(ref_of<DeviceContext>::type dc, int layer)
    {
        //m_h = GDI32::wglCreateContext((HDC)(dc->GetHandle().Use()));
        m_h = WGL::CreateLayerContext((HDC)(dc->GetHandle().Use()), layer);
    }

    WGLContext::~WGLContext()
    {
        auto guiThread = new_ref<PerThread>();
        guiThread->MakeThisWGLContextNotCurrent(this);
        WGL::DeleteContext((HGLRC)(m_h.Use()));
    }

    PrimitiveHandle WGLContext::GetHandle()
    {
        return m_h;
    }

}}}//qor::platform::win
