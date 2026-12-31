// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/version.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_VERSION
#define QOR_PP_H_FRAMEWORK_UI_QURSES_VERSION

namespace qor { namespace ui { namespace qurses {

inline constexpr int PDC_BUILD     = 3908;
inline constexpr int PDC_VER_MAJOR = 3;
inline constexpr int PDC_VER_MINOR = 9;
inline constexpr const char* VERDOT = "3.9";

enum VersionFlag : short {
    DEBUG = 1,
    WIDE  = 2,
    UTF8  = 4,
    DLL   = 8,
    RGB   = 16
};

struct Version {
    short flags       = 0;
    short build       = 0;
    unsigned char major = 0;
    unsigned char minor = 0;
    unsigned char csize = 0;
    unsigned char bsize = 0;
};

}}}//qor::ui::qurses

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_VERSION
