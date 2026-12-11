// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/openglsession.md

#include "src/configuration/configuration.h"
#include "openglsession.h"
#include "src/platform/os/windows/api_layer/opengl/opengl.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    OpenGLSession::OpenGLSession() : m_opengldll("opengl32")
    {

    }

    OpenGLSession::~OpenGLSession()
    {

    }

    void OpenGLSession::Begin(unsigned int mode)
    {
        GL::Begin(mode);
    }

    void OpenGLSession::BlendFunc(unsigned int sfactor, unsigned int dfactor)
    {
        GL::BlendFunc(sfactor, dfactor);
    }

    void OpenGLSession::Clear(unsigned int mask)
    {
        GL::Clear(mask);
    }

    void OpenGLSession::ClearColor(float red, float green, float blue, float alpha)
    {
        GL::ClearColor(red, green, blue, alpha);
    }

    void OpenGLSession::Color3f(float red, float green, float blue)
    {
        GL::Color3f(red, green, blue);
    }

    void OpenGLSession::Enable(unsigned int cap)
    {
        GL::Enable(cap);
    }

    void OpenGLSession::End(void)
    {
        GL::End();
    }

    void OpenGLSession::Flush(void)
    {
        GL::Flush();
    }

    void OpenGLSession::LoadIdentity(void)
    {
        GL::LoadIdentity();
    }

    void OpenGLSession::MatrixMode(unsigned int mode)
    {
        GL::MatrixMode(mode);
    }

    void OpenGLSession::PopMatrix(void)
    {
        GL::PopMatrix();
    }

    void OpenGLSession::PushMatrix(void)
    {
        GL::PushMatrix();
    }

    void OpenGLSession::Vertex3f(float x, float y, float z)
    {
        GL::Vertex3f(x, y, z);
    }

    void OpenGLSession::Viewport(int x, int y, int width, int height)
    {
        GL::Viewport(x, y, width, height);
    }
}}}
