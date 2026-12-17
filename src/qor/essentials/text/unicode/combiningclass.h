// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/unicode/combiningclass.md

#ifndef QOR_PP_H_TEXT_UNICODE_COMBININGCLASS
#define QOR_PP_H_TEXT_UNICODE_COMBININGCLASS

#include <stdint.h>

namespace qor{ namespace unicode{

    enum class combining_class_t
    {
        NOT_REORDERED	= 0,
        OVERLAY		= 1,
        NUKTA		= 7,
        KANA_VOICING	= 8,
        VIRAMA		= 9,

        /* Hebrew */
        CCC10	=  10,
        CCC11	=  11,
        CCC12	=  12,
        CCC13	=  13,
        CCC14	=  14,
        CCC15	=  15,
        CCC16	=  16,
        CCC17	=  17,
        CCC18	=  18,
        CCC19	=  19,
        CCC20	=  20,
        CCC21	=  21,
        CCC22	=  22,
        CCC23	=  23,
        CCC24	=  24,
        CCC25	=  25,
        CCC26	=  26,

        /* Arabic */
        CCC27	=  27,
        CCC28	=  28,
        CCC29	=  29,
        CCC30	=  30,
        CCC31	=  31,
        CCC32	=  32,
        CCC33	=  33,
        CCC34	=  34,
        CCC35	=  35,

        /* Syriac */
        CCC36	=  36,

        /* Telugu */
        CCC84	=  84,
        CCC91	=  91,

        /* Thai */
        CCC103	= 103,
        CCC107	= 107,

        /* Lao */
        CCC118	= 118,
        CCC122	= 122,

        /* Tibetan */
        CCC129	= 129,
        CCC130	= 130,
        CCC132	= 132,

        ATTACHED_BELOW_LEFT	= 200,
        ATTACHED_BELOW		= 202,
        ATTACHED_ABOVE		= 214,
        ATTACHED_ABOVE_RIGHT	= 216,
        BELOW_LEFT			= 218,
        BELOW			= 220,
        BELOW_RIGHT		= 222,
        LEFT			= 224,
        RIGHT			= 226,
        ABOVE_LEFT			= 228,
        ABOVE			= 230,
        ABOVE_RIGHT		= 232,
        DOUBLE_BELOW		= 233,
        DOUBLE_ABOVE		= 234,

        IOTA_SUBSCRIPT		= 240,

        INVALID	= 255
    };

}}//qor::unicode

#endif//QOR_PP_H_TEXT_UNICODE_COMBININGCLASS