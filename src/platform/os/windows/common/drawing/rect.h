// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/common/drawing/rect.md

#ifndef QOR_PP_H_WINDOWS_GUI_RECT
#define QOR_PP_H_WINDOWS_GUI_RECT

#include "point.h"

//All types on this interface must be portable
namespace qor{ namespace platform { namespace win{ 

    struct qor_pp_module_interface(QOR_WINCOMMON) Rect
    {
        long m_left;
        long m_top;
        long m_right;
        long m_bottom;

        bool CopyFrom(const Rect& src);
        bool Equal(const Rect& cmp) const;
        bool Inflate(int dx, int dy);
        static Rect FromIntersection(const Rect& rc1, const Rect& rc2);
        bool IsEmpty() const;
        bool Offset(int dx, int dy);
        bool IsPointInRect(const Point& pt) const;
        bool Set(int left, int top, int right, int bottom);
        bool SetEmpty();
        static Rect FromSubtraction(const Rect& rc1, const Rect& rc2);
        static Rect FromUnion(const Rect& rc1, const Rect& rc2);

        long Width();
        long Height();
    };
}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_RECT