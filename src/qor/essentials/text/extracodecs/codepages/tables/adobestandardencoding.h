// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/tables/adobestandardencoding.md
// GENERATED FILE - DO NOT EDIT.
// Regenerate with tools/codepage-tables/gen_codepage_tables.py --family adobestandardencoding --source <source>.
// Source: Adobe Standard Encoding to Unicode mapping (reversed Format A), table v1.0 (2011 July 12), Unicode, Inc. public MAPPINGS (VENDORS/ADOBE), https://www.unicode.org/Public/MAPPINGS/VENDORS/ADOBE/stdenc.txt, retrieved 25 Dec 2026.
// Source caveat: reversed format (field 1 is the Unicode value, field 2 the Adobe code); non-injective - bytes 0x20, 0x2D, 0xA4, 0xB4 and 0xC5 each carry two Unicode values, so Decode resolves the first match while Encode accepts either value and yields the same byte; byte 0x00 has no source entry and stays unmapped; 149 of 256 bytes are mapped from 154 source rows (no duplicate Unicode values).
// Licence: Unicode, Inc. (1991-2011) hereby grants the right to freely use the information supplied in this file in the creation of products supporting the Unicode Standard, and to make copies of this file in any form for internal or external distribution as long as this notice remains attached - check recorded 25 Dec 2026 (CP-6 gate); notice verified verbatim in the fetched file.

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_ADOBESTANDARDENCODING
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_ADOBESTANDARDENCODING

#include <stdint.h>
#include <array>

namespace qor
{
    namespace tables
    {
        constexpr std::array<uint32_t, 0x100> adobestandardencodingByteToCodePoint =
        {
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000020,	//	SPACE [also U+00A0]
            0x00000021,	//	EXCLAMATION MARK
            0x00000022,	//	QUOTATION MARK
            0x00000023,	//	NUMBER SIGN
            0x00000024,	//	DOLLAR SIGN
            0x00000025,	//	PERCENT SIGN
            0x00000026,	//	AMPERSAND
            0x00002019,	//	RIGHT SINGLE QUOTATION MARK
            0x00000028,	//	LEFT PARENTHESIS
            0x00000029,	//	RIGHT PARENTHESIS
            0x0000002A,	//	ASTERISK
            0x0000002B,	//	PLUS SIGN
            0x0000002C,	//	COMMA
            0x0000002D,	//	HYPHEN-MINUS [also U+00AD]
            0x0000002E,	//	FULL STOP
            0x0000002F,	//	SOLIDUS
            0x00000030,	//	DIGIT ZERO
            0x00000031,	//	DIGIT ONE
            0x00000032,	//	DIGIT TWO
            0x00000033,	//	DIGIT THREE
            0x00000034,	//	DIGIT FOUR
            0x00000035,	//	DIGIT FIVE
            0x00000036,	//	DIGIT SIX
            0x00000037,	//	DIGIT SEVEN
            0x00000038,	//	DIGIT EIGHT
            0x00000039,	//	DIGIT NINE
            0x0000003A,	//	COLON
            0x0000003B,	//	SEMICOLON
            0x0000003C,	//	LESS-THAN SIGN
            0x0000003D,	//	EQUALS SIGN
            0x0000003E,	//	GREATER-THAN SIGN
            0x0000003F,	//	QUESTION MARK
            0x00000040,	//	COMMERCIAL AT
            0x00000041,	//	LATIN CAPITAL LETTER A
            0x00000042,	//	LATIN CAPITAL LETTER B
            0x00000043,	//	LATIN CAPITAL LETTER C
            0x00000044,	//	LATIN CAPITAL LETTER D
            0x00000045,	//	LATIN CAPITAL LETTER E
            0x00000046,	//	LATIN CAPITAL LETTER F
            0x00000047,	//	LATIN CAPITAL LETTER G
            0x00000048,	//	LATIN CAPITAL LETTER H
            0x00000049,	//	LATIN CAPITAL LETTER I
            0x0000004A,	//	LATIN CAPITAL LETTER J
            0x0000004B,	//	LATIN CAPITAL LETTER K
            0x0000004C,	//	LATIN CAPITAL LETTER L
            0x0000004D,	//	LATIN CAPITAL LETTER M
            0x0000004E,	//	LATIN CAPITAL LETTER N
            0x0000004F,	//	LATIN CAPITAL LETTER O
            0x00000050,	//	LATIN CAPITAL LETTER P
            0x00000051,	//	LATIN CAPITAL LETTER Q
            0x00000052,	//	LATIN CAPITAL LETTER R
            0x00000053,	//	LATIN CAPITAL LETTER S
            0x00000054,	//	LATIN CAPITAL LETTER T
            0x00000055,	//	LATIN CAPITAL LETTER U
            0x00000056,	//	LATIN CAPITAL LETTER V
            0x00000057,	//	LATIN CAPITAL LETTER W
            0x00000058,	//	LATIN CAPITAL LETTER X
            0x00000059,	//	LATIN CAPITAL LETTER Y
            0x0000005A,	//	LATIN CAPITAL LETTER Z
            0x0000005B,	//	LEFT SQUARE BRACKET
            0x0000005C,	//	REVERSE SOLIDUS
            0x0000005D,	//	RIGHT SQUARE BRACKET
            0x0000005E,	//	CIRCUMFLEX ACCENT
            0x0000005F,	//	LOW LINE
            0x00002018,	//	LEFT SINGLE QUOTATION MARK
            0x00000061,	//	LATIN SMALL LETTER A
            0x00000062,	//	LATIN SMALL LETTER B
            0x00000063,	//	LATIN SMALL LETTER C
            0x00000064,	//	LATIN SMALL LETTER D
            0x00000065,	//	LATIN SMALL LETTER E
            0x00000066,	//	LATIN SMALL LETTER F
            0x00000067,	//	LATIN SMALL LETTER G
            0x00000068,	//	LATIN SMALL LETTER H
            0x00000069,	//	LATIN SMALL LETTER I
            0x0000006A,	//	LATIN SMALL LETTER J
            0x0000006B,	//	LATIN SMALL LETTER K
            0x0000006C,	//	LATIN SMALL LETTER L
            0x0000006D,	//	LATIN SMALL LETTER M
            0x0000006E,	//	LATIN SMALL LETTER N
            0x0000006F,	//	LATIN SMALL LETTER O
            0x00000070,	//	LATIN SMALL LETTER P
            0x00000071,	//	LATIN SMALL LETTER Q
            0x00000072,	//	LATIN SMALL LETTER R
            0x00000073,	//	LATIN SMALL LETTER S
            0x00000074,	//	LATIN SMALL LETTER T
            0x00000075,	//	LATIN SMALL LETTER U
            0x00000076,	//	LATIN SMALL LETTER V
            0x00000077,	//	LATIN SMALL LETTER W
            0x00000078,	//	LATIN SMALL LETTER X
            0x00000079,	//	LATIN SMALL LETTER Y
            0x0000007A,	//	LATIN SMALL LETTER Z
            0x0000007B,	//	LEFT CURLY BRACKET
            0x0000007C,	//	VERTICAL LINE
            0x0000007D,	//	RIGHT CURLY BRACKET
            0x0000007E,	//	TILDE
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x000000A1,	//	INVERTED EXCLAMATION MARK
            0x000000A2,	//	CENT SIGN
            0x000000A3,	//	POUND SIGN
            0x00002044,	//	FRACTION SLASH [also U+2215]
            0x000000A5,	//	YEN SIGN
            0x00000192,	//	LATIN SMALL LETTER F WITH HOOK
            0x000000A7,	//	SECTION SIGN
            0x000000A4,	//	CURRENCY SIGN
            0x00000027,	//	APOSTROPHE
            0x0000201C,	//	LEFT DOUBLE QUOTATION MARK
            0x000000AB,	//	LEFT-POINTING DOUBLE ANGLE QUOTATION MARK
            0x00002039,	//	SINGLE LEFT-POINTING ANGLE QUOTATION MARK
            0x0000203A,	//	SINGLE RIGHT-POINTING ANGLE QUOTATION MARK
            0x0000FB01,	//	LATIN SMALL LIGATURE FI
            0x0000FB02,	//	LATIN SMALL LIGATURE FL
            0x00000000,	//	<unmapped>
            0x00002013,	//	EN DASH
            0x00002020,	//	DAGGER
            0x00002021,	//	DOUBLE DAGGER
            0x000000B7,	//	MIDDLE DOT [also U+2219]
            0x00000000,	//	<unmapped>
            0x000000B6,	//	PILCROW SIGN
            0x00002022,	//	BULLET
            0x0000201A,	//	SINGLE LOW-9 QUOTATION MARK
            0x0000201E,	//	DOUBLE LOW-9 QUOTATION MARK
            0x0000201D,	//	RIGHT DOUBLE QUOTATION MARK
            0x000000BB,	//	RIGHT-POINTING DOUBLE ANGLE QUOTATION MARK
            0x00002026,	//	HORIZONTAL ELLIPSIS
            0x00002030,	//	PER MILLE SIGN
            0x00000000,	//	<unmapped>
            0x000000BF,	//	INVERTED QUESTION MARK
            0x00000000,	//	<unmapped>
            0x00000060,	//	GRAVE ACCENT
            0x000000B4,	//	ACUTE ACCENT
            0x000002C6,	//	MODIFIER LETTER CIRCUMFLEX ACCENT
            0x000002DC,	//	SMALL TILDE
            0x000000AF,	//	MACRON [also U+02C9]
            0x000002D8,	//	BREVE
            0x000002D9,	//	DOT ABOVE
            0x000000A8,	//	DIAERESIS
            0x00000000,	//	<unmapped>
            0x000002DA,	//	RING ABOVE
            0x000000B8,	//	CEDILLA
            0x00000000,	//	<unmapped>
            0x000002DD,	//	DOUBLE ACUTE ACCENT
            0x000002DB,	//	OGONEK
            0x000002C7,	//	CARON
            0x00002014,	//	EM DASH
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x000000C6,	//	LATIN CAPITAL LETTER AE
            0x00000000,	//	<unmapped>
            0x000000AA,	//	FEMININE ORDINAL INDICATOR
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000141,	//	LATIN CAPITAL LETTER L WITH STROKE
            0x000000D8,	//	LATIN CAPITAL LETTER O WITH STROKE
            0x00000152,	//	LATIN CAPITAL LIGATURE OE
            0x000000BA,	//	MASCULINE ORDINAL INDICATOR
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x000000E6,	//	LATIN SMALL LETTER AE
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000131,	//	LATIN SMALL LETTER DOTLESS I
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000142,	//	LATIN SMALL LETTER L WITH STROKE
            0x000000F8,	//	LATIN SMALL LETTER O WITH STROKE
            0x00000153,	//	LATIN SMALL LIGATURE OE
            0x000000DF,	//	LATIN SMALL LETTER SHARP S
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
        };
        constexpr std::array<uint32_t, 154> adobestandardencodingEncodeCodePoint =
        {
            0x00000020,	//	byte 0x20	SPACE
            0x00000021,	//	byte 0x21	EXCLAMATION MARK
            0x00000022,	//	byte 0x22	QUOTATION MARK
            0x00000023,	//	byte 0x23	NUMBER SIGN
            0x00000024,	//	byte 0x24	DOLLAR SIGN
            0x00000025,	//	byte 0x25	PERCENT SIGN
            0x00000026,	//	byte 0x26	AMPERSAND
            0x00000027,	//	byte 0xA9	APOSTROPHE
            0x00000028,	//	byte 0x28	LEFT PARENTHESIS
            0x00000029,	//	byte 0x29	RIGHT PARENTHESIS
            0x0000002A,	//	byte 0x2A	ASTERISK
            0x0000002B,	//	byte 0x2B	PLUS SIGN
            0x0000002C,	//	byte 0x2C	COMMA
            0x0000002D,	//	byte 0x2D	HYPHEN-MINUS
            0x0000002E,	//	byte 0x2E	FULL STOP
            0x0000002F,	//	byte 0x2F	SOLIDUS
            0x00000030,	//	byte 0x30	DIGIT ZERO
            0x00000031,	//	byte 0x31	DIGIT ONE
            0x00000032,	//	byte 0x32	DIGIT TWO
            0x00000033,	//	byte 0x33	DIGIT THREE
            0x00000034,	//	byte 0x34	DIGIT FOUR
            0x00000035,	//	byte 0x35	DIGIT FIVE
            0x00000036,	//	byte 0x36	DIGIT SIX
            0x00000037,	//	byte 0x37	DIGIT SEVEN
            0x00000038,	//	byte 0x38	DIGIT EIGHT
            0x00000039,	//	byte 0x39	DIGIT NINE
            0x0000003A,	//	byte 0x3A	COLON
            0x0000003B,	//	byte 0x3B	SEMICOLON
            0x0000003C,	//	byte 0x3C	LESS-THAN SIGN
            0x0000003D,	//	byte 0x3D	EQUALS SIGN
            0x0000003E,	//	byte 0x3E	GREATER-THAN SIGN
            0x0000003F,	//	byte 0x3F	QUESTION MARK
            0x00000040,	//	byte 0x40	COMMERCIAL AT
            0x00000041,	//	byte 0x41	LATIN CAPITAL LETTER A
            0x00000042,	//	byte 0x42	LATIN CAPITAL LETTER B
            0x00000043,	//	byte 0x43	LATIN CAPITAL LETTER C
            0x00000044,	//	byte 0x44	LATIN CAPITAL LETTER D
            0x00000045,	//	byte 0x45	LATIN CAPITAL LETTER E
            0x00000046,	//	byte 0x46	LATIN CAPITAL LETTER F
            0x00000047,	//	byte 0x47	LATIN CAPITAL LETTER G
            0x00000048,	//	byte 0x48	LATIN CAPITAL LETTER H
            0x00000049,	//	byte 0x49	LATIN CAPITAL LETTER I
            0x0000004A,	//	byte 0x4A	LATIN CAPITAL LETTER J
            0x0000004B,	//	byte 0x4B	LATIN CAPITAL LETTER K
            0x0000004C,	//	byte 0x4C	LATIN CAPITAL LETTER L
            0x0000004D,	//	byte 0x4D	LATIN CAPITAL LETTER M
            0x0000004E,	//	byte 0x4E	LATIN CAPITAL LETTER N
            0x0000004F,	//	byte 0x4F	LATIN CAPITAL LETTER O
            0x00000050,	//	byte 0x50	LATIN CAPITAL LETTER P
            0x00000051,	//	byte 0x51	LATIN CAPITAL LETTER Q
            0x00000052,	//	byte 0x52	LATIN CAPITAL LETTER R
            0x00000053,	//	byte 0x53	LATIN CAPITAL LETTER S
            0x00000054,	//	byte 0x54	LATIN CAPITAL LETTER T
            0x00000055,	//	byte 0x55	LATIN CAPITAL LETTER U
            0x00000056,	//	byte 0x56	LATIN CAPITAL LETTER V
            0x00000057,	//	byte 0x57	LATIN CAPITAL LETTER W
            0x00000058,	//	byte 0x58	LATIN CAPITAL LETTER X
            0x00000059,	//	byte 0x59	LATIN CAPITAL LETTER Y
            0x0000005A,	//	byte 0x5A	LATIN CAPITAL LETTER Z
            0x0000005B,	//	byte 0x5B	LEFT SQUARE BRACKET
            0x0000005C,	//	byte 0x5C	REVERSE SOLIDUS
            0x0000005D,	//	byte 0x5D	RIGHT SQUARE BRACKET
            0x0000005E,	//	byte 0x5E	CIRCUMFLEX ACCENT
            0x0000005F,	//	byte 0x5F	LOW LINE
            0x00000060,	//	byte 0xC1	GRAVE ACCENT
            0x00000061,	//	byte 0x61	LATIN SMALL LETTER A
            0x00000062,	//	byte 0x62	LATIN SMALL LETTER B
            0x00000063,	//	byte 0x63	LATIN SMALL LETTER C
            0x00000064,	//	byte 0x64	LATIN SMALL LETTER D
            0x00000065,	//	byte 0x65	LATIN SMALL LETTER E
            0x00000066,	//	byte 0x66	LATIN SMALL LETTER F
            0x00000067,	//	byte 0x67	LATIN SMALL LETTER G
            0x00000068,	//	byte 0x68	LATIN SMALL LETTER H
            0x00000069,	//	byte 0x69	LATIN SMALL LETTER I
            0x0000006A,	//	byte 0x6A	LATIN SMALL LETTER J
            0x0000006B,	//	byte 0x6B	LATIN SMALL LETTER K
            0x0000006C,	//	byte 0x6C	LATIN SMALL LETTER L
            0x0000006D,	//	byte 0x6D	LATIN SMALL LETTER M
            0x0000006E,	//	byte 0x6E	LATIN SMALL LETTER N
            0x0000006F,	//	byte 0x6F	LATIN SMALL LETTER O
            0x00000070,	//	byte 0x70	LATIN SMALL LETTER P
            0x00000071,	//	byte 0x71	LATIN SMALL LETTER Q
            0x00000072,	//	byte 0x72	LATIN SMALL LETTER R
            0x00000073,	//	byte 0x73	LATIN SMALL LETTER S
            0x00000074,	//	byte 0x74	LATIN SMALL LETTER T
            0x00000075,	//	byte 0x75	LATIN SMALL LETTER U
            0x00000076,	//	byte 0x76	LATIN SMALL LETTER V
            0x00000077,	//	byte 0x77	LATIN SMALL LETTER W
            0x00000078,	//	byte 0x78	LATIN SMALL LETTER X
            0x00000079,	//	byte 0x79	LATIN SMALL LETTER Y
            0x0000007A,	//	byte 0x7A	LATIN SMALL LETTER Z
            0x0000007B,	//	byte 0x7B	LEFT CURLY BRACKET
            0x0000007C,	//	byte 0x7C	VERTICAL LINE
            0x0000007D,	//	byte 0x7D	RIGHT CURLY BRACKET
            0x0000007E,	//	byte 0x7E	TILDE
            0x000000A0,	//	byte 0x20	NO-BREAK SPACE
            0x000000A1,	//	byte 0xA1	INVERTED EXCLAMATION MARK
            0x000000A2,	//	byte 0xA2	CENT SIGN
            0x000000A3,	//	byte 0xA3	POUND SIGN
            0x000000A4,	//	byte 0xA8	CURRENCY SIGN
            0x000000A5,	//	byte 0xA5	YEN SIGN
            0x000000A7,	//	byte 0xA7	SECTION SIGN
            0x000000A8,	//	byte 0xC8	DIAERESIS
            0x000000AA,	//	byte 0xE3	FEMININE ORDINAL INDICATOR
            0x000000AB,	//	byte 0xAB	LEFT-POINTING DOUBLE ANGLE QUOTATION MARK
            0x000000AD,	//	byte 0x2D	SOFT HYPHEN
            0x000000AF,	//	byte 0xC5	MACRON
            0x000000B4,	//	byte 0xC2	ACUTE ACCENT
            0x000000B6,	//	byte 0xB6	PILCROW SIGN
            0x000000B7,	//	byte 0xB4	MIDDLE DOT
            0x000000B8,	//	byte 0xCB	CEDILLA
            0x000000BA,	//	byte 0xEB	MASCULINE ORDINAL INDICATOR
            0x000000BB,	//	byte 0xBB	RIGHT-POINTING DOUBLE ANGLE QUOTATION MARK
            0x000000BF,	//	byte 0xBF	INVERTED QUESTION MARK
            0x000000C6,	//	byte 0xE1	LATIN CAPITAL LETTER AE
            0x000000D8,	//	byte 0xE9	LATIN CAPITAL LETTER O WITH STROKE
            0x000000DF,	//	byte 0xFB	LATIN SMALL LETTER SHARP S
            0x000000E6,	//	byte 0xF1	LATIN SMALL LETTER AE
            0x000000F8,	//	byte 0xF9	LATIN SMALL LETTER O WITH STROKE
            0x00000131,	//	byte 0xF5	LATIN SMALL LETTER DOTLESS I
            0x00000141,	//	byte 0xE8	LATIN CAPITAL LETTER L WITH STROKE
            0x00000142,	//	byte 0xF8	LATIN SMALL LETTER L WITH STROKE
            0x00000152,	//	byte 0xEA	LATIN CAPITAL LIGATURE OE
            0x00000153,	//	byte 0xFA	LATIN SMALL LIGATURE OE
            0x00000192,	//	byte 0xA6	LATIN SMALL LETTER F WITH HOOK
            0x000002C6,	//	byte 0xC3	MODIFIER LETTER CIRCUMFLEX ACCENT
            0x000002C7,	//	byte 0xCF	CARON
            0x000002C9,	//	byte 0xC5	MODIFIER LETTER MACRON
            0x000002D8,	//	byte 0xC6	BREVE
            0x000002D9,	//	byte 0xC7	DOT ABOVE
            0x000002DA,	//	byte 0xCA	RING ABOVE
            0x000002DB,	//	byte 0xCE	OGONEK
            0x000002DC,	//	byte 0xC4	SMALL TILDE
            0x000002DD,	//	byte 0xCD	DOUBLE ACUTE ACCENT
            0x00002013,	//	byte 0xB1	EN DASH
            0x00002014,	//	byte 0xD0	EM DASH
            0x00002018,	//	byte 0x60	LEFT SINGLE QUOTATION MARK
            0x00002019,	//	byte 0x27	RIGHT SINGLE QUOTATION MARK
            0x0000201A,	//	byte 0xB8	SINGLE LOW-9 QUOTATION MARK
            0x0000201C,	//	byte 0xAA	LEFT DOUBLE QUOTATION MARK
            0x0000201D,	//	byte 0xBA	RIGHT DOUBLE QUOTATION MARK
            0x0000201E,	//	byte 0xB9	DOUBLE LOW-9 QUOTATION MARK
            0x00002020,	//	byte 0xB2	DAGGER
            0x00002021,	//	byte 0xB3	DOUBLE DAGGER
            0x00002022,	//	byte 0xB7	BULLET
            0x00002026,	//	byte 0xBC	HORIZONTAL ELLIPSIS
            0x00002030,	//	byte 0xBD	PER MILLE SIGN
            0x00002039,	//	byte 0xAC	SINGLE LEFT-POINTING ANGLE QUOTATION MARK
            0x0000203A,	//	byte 0xAD	SINGLE RIGHT-POINTING ANGLE QUOTATION MARK
            0x00002044,	//	byte 0xA4	FRACTION SLASH
            0x00002215,	//	byte 0xA4	DIVISION SLASH
            0x00002219,	//	byte 0xB4	BULLET OPERATOR
            0x0000FB01,	//	byte 0xAE	LATIN SMALL LIGATURE FI
            0x0000FB02,	//	byte 0xAF	LATIN SMALL LIGATURE FL
        };
        constexpr std::array<uint8_t, 154> adobestandardencodingEncodeByte =
        {
            0x20,	//	U+0020
            0x21,	//	U+0021
            0x22,	//	U+0022
            0x23,	//	U+0023
            0x24,	//	U+0024
            0x25,	//	U+0025
            0x26,	//	U+0026
            0xA9,	//	U+0027
            0x28,	//	U+0028
            0x29,	//	U+0029
            0x2A,	//	U+002A
            0x2B,	//	U+002B
            0x2C,	//	U+002C
            0x2D,	//	U+002D
            0x2E,	//	U+002E
            0x2F,	//	U+002F
            0x30,	//	U+0030
            0x31,	//	U+0031
            0x32,	//	U+0032
            0x33,	//	U+0033
            0x34,	//	U+0034
            0x35,	//	U+0035
            0x36,	//	U+0036
            0x37,	//	U+0037
            0x38,	//	U+0038
            0x39,	//	U+0039
            0x3A,	//	U+003A
            0x3B,	//	U+003B
            0x3C,	//	U+003C
            0x3D,	//	U+003D
            0x3E,	//	U+003E
            0x3F,	//	U+003F
            0x40,	//	U+0040
            0x41,	//	U+0041
            0x42,	//	U+0042
            0x43,	//	U+0043
            0x44,	//	U+0044
            0x45,	//	U+0045
            0x46,	//	U+0046
            0x47,	//	U+0047
            0x48,	//	U+0048
            0x49,	//	U+0049
            0x4A,	//	U+004A
            0x4B,	//	U+004B
            0x4C,	//	U+004C
            0x4D,	//	U+004D
            0x4E,	//	U+004E
            0x4F,	//	U+004F
            0x50,	//	U+0050
            0x51,	//	U+0051
            0x52,	//	U+0052
            0x53,	//	U+0053
            0x54,	//	U+0054
            0x55,	//	U+0055
            0x56,	//	U+0056
            0x57,	//	U+0057
            0x58,	//	U+0058
            0x59,	//	U+0059
            0x5A,	//	U+005A
            0x5B,	//	U+005B
            0x5C,	//	U+005C
            0x5D,	//	U+005D
            0x5E,	//	U+005E
            0x5F,	//	U+005F
            0xC1,	//	U+0060
            0x61,	//	U+0061
            0x62,	//	U+0062
            0x63,	//	U+0063
            0x64,	//	U+0064
            0x65,	//	U+0065
            0x66,	//	U+0066
            0x67,	//	U+0067
            0x68,	//	U+0068
            0x69,	//	U+0069
            0x6A,	//	U+006A
            0x6B,	//	U+006B
            0x6C,	//	U+006C
            0x6D,	//	U+006D
            0x6E,	//	U+006E
            0x6F,	//	U+006F
            0x70,	//	U+0070
            0x71,	//	U+0071
            0x72,	//	U+0072
            0x73,	//	U+0073
            0x74,	//	U+0074
            0x75,	//	U+0075
            0x76,	//	U+0076
            0x77,	//	U+0077
            0x78,	//	U+0078
            0x79,	//	U+0079
            0x7A,	//	U+007A
            0x7B,	//	U+007B
            0x7C,	//	U+007C
            0x7D,	//	U+007D
            0x7E,	//	U+007E
            0x20,	//	U+00A0
            0xA1,	//	U+00A1
            0xA2,	//	U+00A2
            0xA3,	//	U+00A3
            0xA8,	//	U+00A4
            0xA5,	//	U+00A5
            0xA7,	//	U+00A7
            0xC8,	//	U+00A8
            0xE3,	//	U+00AA
            0xAB,	//	U+00AB
            0x2D,	//	U+00AD
            0xC5,	//	U+00AF
            0xC2,	//	U+00B4
            0xB6,	//	U+00B6
            0xB4,	//	U+00B7
            0xCB,	//	U+00B8
            0xEB,	//	U+00BA
            0xBB,	//	U+00BB
            0xBF,	//	U+00BF
            0xE1,	//	U+00C6
            0xE9,	//	U+00D8
            0xFB,	//	U+00DF
            0xF1,	//	U+00E6
            0xF9,	//	U+00F8
            0xF5,	//	U+0131
            0xE8,	//	U+0141
            0xF8,	//	U+0142
            0xEA,	//	U+0152
            0xFA,	//	U+0153
            0xA6,	//	U+0192
            0xC3,	//	U+02C6
            0xCF,	//	U+02C7
            0xC5,	//	U+02C9
            0xC6,	//	U+02D8
            0xC7,	//	U+02D9
            0xCA,	//	U+02DA
            0xCE,	//	U+02DB
            0xC4,	//	U+02DC
            0xCD,	//	U+02DD
            0xB1,	//	U+2013
            0xD0,	//	U+2014
            0x60,	//	U+2018
            0x27,	//	U+2019
            0xB8,	//	U+201A
            0xAA,	//	U+201C
            0xBA,	//	U+201D
            0xB9,	//	U+201E
            0xB2,	//	U+2020
            0xB3,	//	U+2021
            0xB7,	//	U+2022
            0xBC,	//	U+2026
            0xBD,	//	U+2030
            0xAC,	//	U+2039
            0xAD,	//	U+203A
            0xA4,	//	U+2044
            0xA4,	//	U+2215
            0xB4,	//	U+2219
            0xAE,	//	U+FB01
            0xAF,	//	U+FB02
        };
    }
}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_ADOBESTANDARDENCODING
