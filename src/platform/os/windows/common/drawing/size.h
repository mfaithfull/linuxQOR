// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/common/drawing/size.md

#ifndef QOR_PP_H_WINDOWS_GUI_SIZE
#define QOR_PP_H_WINDOWS_GUI_SIZE

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    struct Size
    {
        long m_x;
        long m_y;
    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_SIZE