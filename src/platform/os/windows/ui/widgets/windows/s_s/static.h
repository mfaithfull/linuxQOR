// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/s_s/static.md

#ifndef QOR_PP_H_WINDOWS_GUI_STATIC
#define QOR_PP_H_WINDOWS_GUI_STATIC

#include "src/platform/os/windows/ui/gui/window.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    class qor_pp_module_interface(QOR_WINWIDGETS) Static : public Window
    {
    public:

        //Static Control Styles
        static const unsigned long SLeft =         0x00000000;
        static const unsigned long SCenter =       0x00000001;
        static const unsigned long SRight =        0x00000002;
        static const unsigned long SIcon =         0x00000003;
        static const unsigned long SBlackRect =    0x00000004;
        static const unsigned long SGrayRect =     0x00000005;
        static const unsigned long SWhiteRect =    0x00000006;
        static const unsigned long SBlackFrame =   0x00000007;
        static const unsigned long SGrayFrame =    0x00000008;
        static const unsigned long SWhiteFrame =   0x00000009;
        static const unsigned long SUserItem =     0x0000000A;
        static const unsigned long SSimple =       0x0000000B;
        static const unsigned long SLeftNoWordWrap=0x0000000C;
        static const unsigned long SOwnerDraw =    0x0000000D;
        static const unsigned long SBitmap =       0x0000000E;
        static const unsigned long SEnhMetaFile =  0x0000000F;
        static const unsigned long SEtchedHorz =   0x00000010;
        static const unsigned long SEtchedVert =   0x00000011;
        static const unsigned long SEtchedFrame =  0x00000012;
        static const unsigned long STypeMask =     0x0000001F;
        static const unsigned long SRealSizeCtrl = 0x00000040;
        static const unsigned long SNoPrefix =     0x00000080;//Don't do "&" character translation
        static const unsigned long SNotify =       0x00000100;
        static const unsigned long SCenterImage =  0x00000200;
        static const unsigned long SRightJust =    0x00000400;
        static const unsigned long SRealSizeImage =0x00000800;
        static const unsigned long SSunken =       0x00001000;
        static const unsigned long SEditControl =  0x00002000;
        static const unsigned long SEndEllipsis =  0x00004000;
        static const unsigned long SPathEllipsis = 0x00008000;
        static const unsigned long SWordEllipsis = 0x0000C000;
        static const unsigned long SEllipsisMask = 0x0000C000;

        //Static Control Mesages
        static const unsigned int SetIcon      = 0x0170;
        static const unsigned int GetIcon      = 0x0171;
        static const unsigned int SetImage     = 0x0172;
        static const unsigned int GetImage     = 0x0173;
        static const unsigned int Clicked      = 0;
        static const unsigned int DblClk       = 1;
        static const unsigned int Enable       = 2;
        static const unsigned int Disable      = 3;

        Static();        
        Static(const PrimitiveHandle& h);

    };
        
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_STATIC