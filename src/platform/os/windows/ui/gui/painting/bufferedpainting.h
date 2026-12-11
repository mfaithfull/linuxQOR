// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/painting/bufferedpainting.md

#ifndef QOR_PP_H_WINDOWS_GUI_PAINTING_BUFFEREDPAINTING
#define QOR_PP_H_WINDOWS_GUI_PAINTING_BUFFEREDPAINTING

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{

    class qor_pp_module_interface(QOR_WINGUI) BufferedPainting
    {
    public:
        BufferedPainting();
        virtual ~BufferedPainting();
    };

}}}//qor::platform::nswindow

#endif//QOR_PP_H_WINDOWS_GUI_PAINTING_BUFFEREDPAINTING