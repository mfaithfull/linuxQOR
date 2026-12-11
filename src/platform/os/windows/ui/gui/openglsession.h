// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/openglsession.md

#ifndef QOR_PP_H_WINDOWS_GUI_OPENGLSESSION
#define QOR_PP_H_WINDOWS_GUI_OPENGLSESSION

#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"
#include "src/platform/os/windows/app/dynamiclibrary/dynamiclibrary.h"

namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINGUI) OpenGLSession final
    {
    public:

        static const unsigned int TRIANGLES                     = 0x0004;

        static const unsigned int ALPHA_TEST                    = 0x0BC0;
        static const unsigned int DEPTH_TEST                    = 0x0B71;

        static const unsigned int COLOR_MATERIAL                = 0x0B57;
        static const unsigned int LIGHTING                      = 0x0B50;
        static const unsigned int LIGHT0                        = 0x4000;
        static const unsigned int BLEND                         = 0x0BE2;

        static const unsigned int SRC_ALPHA                     = 0x0302;
        static const unsigned int ONE_MINUS_SRC_ALPHA           = 0x0303;

        static const unsigned int PROJECTION                    = 0x1701;
        static const unsigned int MODELVIEW                     = 0x1700;

        static const unsigned int COLOR_BUFFER_BIT              = 0x00004000;
        static const unsigned int DEPTH_BUFFER_BIT              = 0x00000100;

        OpenGLSession();
        ~OpenGLSession();

        void Begin(unsigned int mode);
        void BlendFunc(unsigned int sfactor, unsigned int dfactor);
        void Clear(unsigned int mask);
        void ClearColor(float red, float green, float blue, float alpha);
        void Color3f(float red, float green, float blue);
        void Enable(unsigned int cap);
        void End(void);
        void Flush(void);
        void LoadIdentity(void);
        void MatrixMode(unsigned int mode);
        void PopMatrix(void);
        void PushMatrix(void);
        void Vertex3f(float x, float y, float z);
        void Viewport(int x, int y, int width, int height);

    private:

        qor::framework::win::DynamicLibrary m_opengldll;

    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_OPENGLSESSION
