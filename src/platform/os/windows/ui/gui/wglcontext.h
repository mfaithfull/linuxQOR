// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/wglcontext.md

#ifndef QOR_PP_H_WINDOWS_GUI_WGLCONTEXT
#define QOR_PP_H_WINDOWS_GUI_WGLCONTEXT

#include "src/platform/os/windows/ui/gdi/gdiobjects/devicecontext.h"

namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINGUI) WGLContext
    {
    public:

        WGLContext(ref_of<DeviceContext>::type dc, int layer = 0);
        ~WGLContext();

        PrimitiveHandle GetHandle();
        //static ref_of<WGLContext>::type GetCurrent();
        //static HDC   wglGetCurrentDC(VOID);
        /*

        static BOOL wglCopyContext(HGLRC, HGLRC, UINT);
        //static BOOL  wglDeleteContext(HGLRC);

        static PROC  wglGetProcAddress(LPCSTR);
        static BOOL  wglShareLists(HGLRC, HGLRC);
        static BOOL  wglUseFontBitmapsT(HDC, DWORD, DWORD, DWORD);
        static BOOL  wglUseFontOutlinesT(HDC, DWORD, DWORD, DWORD, FLOAT, FLOAT, int, LPGLYPHMETRICSFLOAT);
        static BOOL  wglDescribeLayerPlane(HDC, int, int, UINT, LPLAYERPLANEDESCRIPTOR);
        static int   wglSetLayerPaletteEntries(HDC, int, int, int, CONST COLORREF *);
        static int   wglGetLayerPaletteEntries(HDC, int, int, int, COLORREF *);
        static BOOL  wglRealizeLayerPalette(HDC, int, BOOL);
        static BOOL  wglSwapLayerBuffers(HDC, UINT);
        static DWORD wglSwapMultipleBuffers(UINT, CONST WGLSWAP *);
        */

    private:

        PrimitiveHandle m_h;

    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_WGLCONTEXT
