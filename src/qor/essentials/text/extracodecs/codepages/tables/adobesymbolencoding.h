// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/tables/adobesymbolencoding.md
// GENERATED FILE - DO NOT EDIT.
// Regenerate with tools/codepage-tables/gen_codepage_tables.py --family adobesymbolencoding --source <source>.
// Source: Adobe Symbol Encoding to Unicode mapping (reversed Format A), table v1.0 (2011 July 12), Unicode, Inc. public MAPPINGS (VENDORS/ADOBE), https://www.unicode.org/Public/MAPPINGS/VENDORS/ADOBE/symbol.txt, retrieved 25 Dec 2026.
// Source caveat: reversed format (field 1 is the Unicode value, field 2 the Adobe code); non-injective - bytes 0x20, 0x44, 0x57, 0x6D and 0xA4 each carry two Unicode values, so Decode resolves the first match while Encode accepts either value and yields the same byte; byte 0x00 has no source entry and stays unmapped; 189 of 256 bytes are mapped from 194 source rows (no duplicate Unicode values).
// Licence: Unicode, Inc. (1991-2011) hereby grants the right to freely use the information supplied in this file in the creation of products supporting the Unicode Standard, and to make copies of this file in any form for internal or external distribution as long as this notice remains attached - check recorded 25 Dec 2026 (CP-6 gate); notice verified verbatim in the fetched file.

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_ADOBESYMBOLENCODING
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_ADOBESYMBOLENCODING

#include <stdint.h>
#include <array>

namespace qor
{
    namespace tables
    {
        constexpr std::array<uint32_t, 0x100> adobesymbolencodingByteToCodePoint =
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
            0x00002200,	//	FOR ALL
            0x00000023,	//	NUMBER SIGN
            0x00002203,	//	THERE EXISTS
            0x00000025,	//	PERCENT SIGN
            0x00000026,	//	AMPERSAND
            0x0000220B,	//	CONTAINS AS MEMBER
            0x00000028,	//	LEFT PARENTHESIS
            0x00000029,	//	RIGHT PARENTHESIS
            0x00002217,	//	ASTERISK OPERATOR
            0x0000002B,	//	PLUS SIGN
            0x0000002C,	//	COMMA
            0x00002212,	//	MINUS SIGN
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
            0x00002245,	//	APPROXIMATELY EQUAL TO
            0x00000391,	//	GREEK CAPITAL LETTER ALPHA
            0x00000392,	//	GREEK CAPITAL LETTER BETA
            0x000003A7,	//	GREEK CAPITAL LETTER CHI
            0x00000394,	//	GREEK CAPITAL LETTER DELTA [also U+2206]
            0x00000395,	//	GREEK CAPITAL LETTER EPSILON
            0x000003A6,	//	GREEK CAPITAL LETTER PHI
            0x00000393,	//	GREEK CAPITAL LETTER GAMMA
            0x00000397,	//	GREEK CAPITAL LETTER ETA
            0x00000399,	//	GREEK CAPITAL LETTER IOTA
            0x000003D1,	//	GREEK THETA SYMBOL
            0x0000039A,	//	GREEK CAPITAL LETTER KAPPA
            0x0000039B,	//	GREEK CAPITAL LETTER LAMDA
            0x0000039C,	//	GREEK CAPITAL LETTER MU
            0x0000039D,	//	GREEK CAPITAL LETTER NU
            0x0000039F,	//	GREEK CAPITAL LETTER OMICRON
            0x000003A0,	//	GREEK CAPITAL LETTER PI
            0x00000398,	//	GREEK CAPITAL LETTER THETA
            0x000003A1,	//	GREEK CAPITAL LETTER RHO
            0x000003A3,	//	GREEK CAPITAL LETTER SIGMA
            0x000003A4,	//	GREEK CAPITAL LETTER TAU
            0x000003A5,	//	GREEK CAPITAL LETTER UPSILON
            0x000003C2,	//	GREEK SMALL LETTER FINAL SIGMA
            0x000003A9,	//	GREEK CAPITAL LETTER OMEGA [also U+2126]
            0x0000039E,	//	GREEK CAPITAL LETTER XI
            0x000003A8,	//	GREEK CAPITAL LETTER PSI
            0x00000396,	//	GREEK CAPITAL LETTER ZETA
            0x0000005B,	//	LEFT SQUARE BRACKET
            0x00002234,	//	THEREFORE
            0x0000005D,	//	RIGHT SQUARE BRACKET
            0x000022A5,	//	UP TACK
            0x0000005F,	//	LOW LINE
            0x0000F8E5,	//	RADICAL EXTENDER
            0x000003B1,	//	GREEK SMALL LETTER ALPHA
            0x000003B2,	//	GREEK SMALL LETTER BETA
            0x000003C7,	//	GREEK SMALL LETTER CHI
            0x000003B4,	//	GREEK SMALL LETTER DELTA
            0x000003B5,	//	GREEK SMALL LETTER EPSILON
            0x000003C6,	//	GREEK SMALL LETTER PHI
            0x000003B3,	//	GREEK SMALL LETTER GAMMA
            0x000003B7,	//	GREEK SMALL LETTER ETA
            0x000003B9,	//	GREEK SMALL LETTER IOTA
            0x000003D5,	//	GREEK PHI SYMBOL
            0x000003BA,	//	GREEK SMALL LETTER KAPPA
            0x000003BB,	//	GREEK SMALL LETTER LAMDA
            0x000000B5,	//	MICRO SIGN [also U+03BC]
            0x000003BD,	//	GREEK SMALL LETTER NU
            0x000003BF,	//	GREEK SMALL LETTER OMICRON
            0x000003C0,	//	GREEK SMALL LETTER PI
            0x000003B8,	//	GREEK SMALL LETTER THETA
            0x000003C1,	//	GREEK SMALL LETTER RHO
            0x000003C3,	//	GREEK SMALL LETTER SIGMA
            0x000003C4,	//	GREEK SMALL LETTER TAU
            0x000003C5,	//	GREEK SMALL LETTER UPSILON
            0x000003D6,	//	GREEK PI SYMBOL
            0x000003C9,	//	GREEK SMALL LETTER OMEGA
            0x000003BE,	//	GREEK SMALL LETTER XI
            0x000003C8,	//	GREEK SMALL LETTER PSI
            0x000003B6,	//	GREEK SMALL LETTER ZETA
            0x0000007B,	//	LEFT CURLY BRACKET
            0x0000007C,	//	VERTICAL LINE
            0x0000007D,	//	RIGHT CURLY BRACKET
            0x0000223C,	//	TILDE OPERATOR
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
            0x000020AC,	//	EURO SIGN
            0x000003D2,	//	GREEK UPSILON WITH HOOK SYMBOL
            0x00002032,	//	PRIME
            0x00002264,	//	LESS-THAN OR EQUAL TO
            0x00002044,	//	FRACTION SLASH [also U+2215]
            0x0000221E,	//	INFINITY
            0x00000192,	//	LATIN SMALL LETTER F WITH HOOK
            0x00002663,	//	BLACK CLUB SUIT
            0x00002666,	//	BLACK DIAMOND SUIT
            0x00002665,	//	BLACK HEART SUIT
            0x00002660,	//	BLACK SPADE SUIT
            0x00002194,	//	LEFT RIGHT ARROW
            0x00002190,	//	LEFTWARDS ARROW
            0x00002191,	//	UPWARDS ARROW
            0x00002192,	//	RIGHTWARDS ARROW
            0x00002193,	//	DOWNWARDS ARROW
            0x000000B0,	//	DEGREE SIGN
            0x000000B1,	//	PLUS-MINUS SIGN
            0x00002033,	//	DOUBLE PRIME
            0x00002265,	//	GREATER-THAN OR EQUAL TO
            0x000000D7,	//	MULTIPLICATION SIGN
            0x0000221D,	//	PROPORTIONAL TO
            0x00002202,	//	PARTIAL DIFFERENTIAL
            0x00002022,	//	BULLET
            0x000000F7,	//	DIVISION SIGN
            0x00002260,	//	NOT EQUAL TO
            0x00002261,	//	IDENTICAL TO
            0x00002248,	//	ALMOST EQUAL TO
            0x00002026,	//	HORIZONTAL ELLIPSIS
            0x0000F8E6,	//	VERTICAL ARROW EXTENDER
            0x0000F8E7,	//	HORIZONTAL ARROW EXTENDER
            0x000021B5,	//	DOWNWARDS ARROW WITH CORNER LEFTWARDS
            0x00002135,	//	ALEF SYMBOL
            0x00002111,	//	BLACK-LETTER CAPITAL I
            0x0000211C,	//	BLACK-LETTER CAPITAL R
            0x00002118,	//	SCRIPT CAPITAL P
            0x00002297,	//	CIRCLED TIMES
            0x00002295,	//	CIRCLED PLUS
            0x00002205,	//	EMPTY SET
            0x00002229,	//	INTERSECTION
            0x0000222A,	//	UNION
            0x00002283,	//	SUPERSET OF
            0x00002287,	//	SUPERSET OF OR EQUAL TO
            0x00002284,	//	NOT A SUBSET OF
            0x00002282,	//	SUBSET OF
            0x00002286,	//	SUBSET OF OR EQUAL TO
            0x00002208,	//	ELEMENT OF
            0x00002209,	//	NOT AN ELEMENT OF
            0x00002220,	//	ANGLE
            0x00002207,	//	NABLA
            0x0000F6DA,	//	REGISTERED SIGN SERIF
            0x0000F6D9,	//	COPYRIGHT SIGN SERIF
            0x0000F6DB,	//	TRADE MARK SIGN SERIF
            0x0000220F,	//	N-ARY PRODUCT
            0x0000221A,	//	SQUARE ROOT
            0x000022C5,	//	DOT OPERATOR
            0x000000AC,	//	NOT SIGN
            0x00002227,	//	LOGICAL AND
            0x00002228,	//	LOGICAL OR
            0x000021D4,	//	LEFT RIGHT DOUBLE ARROW
            0x000021D0,	//	LEFTWARDS DOUBLE ARROW
            0x000021D1,	//	UPWARDS DOUBLE ARROW
            0x000021D2,	//	RIGHTWARDS DOUBLE ARROW
            0x000021D3,	//	DOWNWARDS DOUBLE ARROW
            0x000025CA,	//	LOZENGE
            0x00002329,	//	LEFT-POINTING ANGLE BRACKET
            0x0000F8E8,	//	REGISTERED SIGN SANS SERIF
            0x0000F8E9,	//	COPYRIGHT SIGN SANS SERIF
            0x0000F8EA,	//	TRADE MARK SIGN SANS SERIF
            0x00002211,	//	N-ARY SUMMATION
            0x0000F8EB,	//	LEFT PAREN TOP
            0x0000F8EC,	//	LEFT PAREN EXTENDER
            0x0000F8ED,	//	LEFT PAREN BOTTOM
            0x0000F8EE,	//	LEFT SQUARE BRACKET TOP
            0x0000F8EF,	//	LEFT SQUARE BRACKET EXTENDER
            0x0000F8F0,	//	LEFT SQUARE BRACKET BOTTOM
            0x0000F8F1,	//	LEFT CURLY BRACKET TOP
            0x0000F8F2,	//	LEFT CURLY BRACKET MID
            0x0000F8F3,	//	LEFT CURLY BRACKET BOTTOM
            0x0000F8F4,	//	CURLY BRACKET EXTENDER
            0x00000000,	//	<unmapped>
            0x0000232A,	//	RIGHT-POINTING ANGLE BRACKET
            0x0000222B,	//	INTEGRAL
            0x00002320,	//	TOP HALF INTEGRAL
            0x0000F8F5,	//	INTEGRAL EXTENDER
            0x00002321,	//	BOTTOM HALF INTEGRAL
            0x0000F8F6,	//	RIGHT PAREN TOP
            0x0000F8F7,	//	RIGHT PAREN EXTENDER
            0x0000F8F8,	//	RIGHT PAREN BOTTOM
            0x0000F8F9,	//	RIGHT SQUARE BRACKET TOP
            0x0000F8FA,	//	RIGHT SQUARE BRACKET EXTENDER
            0x0000F8FB,	//	RIGHT SQUARE BRACKET BOTTOM
            0x0000F8FC,	//	RIGHT CURLY BRACKET TOP
            0x0000F8FD,	//	RIGHT CURLY BRACKET MID
            0x0000F8FE,	//	RIGHT CURLY BRACKET BOTTOM
            0x00000000,	//	<unmapped>
        };
        constexpr std::array<uint32_t, 194> adobesymbolencodingEncodeCodePoint =
        {
            0x00000020,	//	byte 0x20	SPACE
            0x00000021,	//	byte 0x21	EXCLAMATION MARK
            0x00000023,	//	byte 0x23	NUMBER SIGN
            0x00000025,	//	byte 0x25	PERCENT SIGN
            0x00000026,	//	byte 0x26	AMPERSAND
            0x00000028,	//	byte 0x28	LEFT PARENTHESIS
            0x00000029,	//	byte 0x29	RIGHT PARENTHESIS
            0x0000002B,	//	byte 0x2B	PLUS SIGN
            0x0000002C,	//	byte 0x2C	COMMA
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
            0x0000005B,	//	byte 0x5B	LEFT SQUARE BRACKET
            0x0000005D,	//	byte 0x5D	RIGHT SQUARE BRACKET
            0x0000005F,	//	byte 0x5F	LOW LINE
            0x0000007B,	//	byte 0x7B	LEFT CURLY BRACKET
            0x0000007C,	//	byte 0x7C	VERTICAL LINE
            0x0000007D,	//	byte 0x7D	RIGHT CURLY BRACKET
            0x000000A0,	//	byte 0x20	NO-BREAK SPACE
            0x000000AC,	//	byte 0xD8	NOT SIGN
            0x000000B0,	//	byte 0xB0	DEGREE SIGN
            0x000000B1,	//	byte 0xB1	PLUS-MINUS SIGN
            0x000000B5,	//	byte 0x6D	MICRO SIGN
            0x000000D7,	//	byte 0xB4	MULTIPLICATION SIGN
            0x000000F7,	//	byte 0xB8	DIVISION SIGN
            0x00000192,	//	byte 0xA6	LATIN SMALL LETTER F WITH HOOK
            0x00000391,	//	byte 0x41	GREEK CAPITAL LETTER ALPHA
            0x00000392,	//	byte 0x42	GREEK CAPITAL LETTER BETA
            0x00000393,	//	byte 0x47	GREEK CAPITAL LETTER GAMMA
            0x00000394,	//	byte 0x44	GREEK CAPITAL LETTER DELTA
            0x00000395,	//	byte 0x45	GREEK CAPITAL LETTER EPSILON
            0x00000396,	//	byte 0x5A	GREEK CAPITAL LETTER ZETA
            0x00000397,	//	byte 0x48	GREEK CAPITAL LETTER ETA
            0x00000398,	//	byte 0x51	GREEK CAPITAL LETTER THETA
            0x00000399,	//	byte 0x49	GREEK CAPITAL LETTER IOTA
            0x0000039A,	//	byte 0x4B	GREEK CAPITAL LETTER KAPPA
            0x0000039B,	//	byte 0x4C	GREEK CAPITAL LETTER LAMDA
            0x0000039C,	//	byte 0x4D	GREEK CAPITAL LETTER MU
            0x0000039D,	//	byte 0x4E	GREEK CAPITAL LETTER NU
            0x0000039E,	//	byte 0x58	GREEK CAPITAL LETTER XI
            0x0000039F,	//	byte 0x4F	GREEK CAPITAL LETTER OMICRON
            0x000003A0,	//	byte 0x50	GREEK CAPITAL LETTER PI
            0x000003A1,	//	byte 0x52	GREEK CAPITAL LETTER RHO
            0x000003A3,	//	byte 0x53	GREEK CAPITAL LETTER SIGMA
            0x000003A4,	//	byte 0x54	GREEK CAPITAL LETTER TAU
            0x000003A5,	//	byte 0x55	GREEK CAPITAL LETTER UPSILON
            0x000003A6,	//	byte 0x46	GREEK CAPITAL LETTER PHI
            0x000003A7,	//	byte 0x43	GREEK CAPITAL LETTER CHI
            0x000003A8,	//	byte 0x59	GREEK CAPITAL LETTER PSI
            0x000003A9,	//	byte 0x57	GREEK CAPITAL LETTER OMEGA
            0x000003B1,	//	byte 0x61	GREEK SMALL LETTER ALPHA
            0x000003B2,	//	byte 0x62	GREEK SMALL LETTER BETA
            0x000003B3,	//	byte 0x67	GREEK SMALL LETTER GAMMA
            0x000003B4,	//	byte 0x64	GREEK SMALL LETTER DELTA
            0x000003B5,	//	byte 0x65	GREEK SMALL LETTER EPSILON
            0x000003B6,	//	byte 0x7A	GREEK SMALL LETTER ZETA
            0x000003B7,	//	byte 0x68	GREEK SMALL LETTER ETA
            0x000003B8,	//	byte 0x71	GREEK SMALL LETTER THETA
            0x000003B9,	//	byte 0x69	GREEK SMALL LETTER IOTA
            0x000003BA,	//	byte 0x6B	GREEK SMALL LETTER KAPPA
            0x000003BB,	//	byte 0x6C	GREEK SMALL LETTER LAMDA
            0x000003BC,	//	byte 0x6D	GREEK SMALL LETTER MU
            0x000003BD,	//	byte 0x6E	GREEK SMALL LETTER NU
            0x000003BE,	//	byte 0x78	GREEK SMALL LETTER XI
            0x000003BF,	//	byte 0x6F	GREEK SMALL LETTER OMICRON
            0x000003C0,	//	byte 0x70	GREEK SMALL LETTER PI
            0x000003C1,	//	byte 0x72	GREEK SMALL LETTER RHO
            0x000003C2,	//	byte 0x56	GREEK SMALL LETTER FINAL SIGMA
            0x000003C3,	//	byte 0x73	GREEK SMALL LETTER SIGMA
            0x000003C4,	//	byte 0x74	GREEK SMALL LETTER TAU
            0x000003C5,	//	byte 0x75	GREEK SMALL LETTER UPSILON
            0x000003C6,	//	byte 0x66	GREEK SMALL LETTER PHI
            0x000003C7,	//	byte 0x63	GREEK SMALL LETTER CHI
            0x000003C8,	//	byte 0x79	GREEK SMALL LETTER PSI
            0x000003C9,	//	byte 0x77	GREEK SMALL LETTER OMEGA
            0x000003D1,	//	byte 0x4A	GREEK THETA SYMBOL
            0x000003D2,	//	byte 0xA1	GREEK UPSILON WITH HOOK SYMBOL
            0x000003D5,	//	byte 0x6A	GREEK PHI SYMBOL
            0x000003D6,	//	byte 0x76	GREEK PI SYMBOL
            0x00002022,	//	byte 0xB7	BULLET
            0x00002026,	//	byte 0xBC	HORIZONTAL ELLIPSIS
            0x00002032,	//	byte 0xA2	PRIME
            0x00002033,	//	byte 0xB2	DOUBLE PRIME
            0x00002044,	//	byte 0xA4	FRACTION SLASH
            0x000020AC,	//	byte 0xA0	EURO SIGN
            0x00002111,	//	byte 0xC1	BLACK-LETTER CAPITAL I
            0x00002118,	//	byte 0xC3	SCRIPT CAPITAL P
            0x0000211C,	//	byte 0xC2	BLACK-LETTER CAPITAL R
            0x00002126,	//	byte 0x57	OHM SIGN
            0x00002135,	//	byte 0xC0	ALEF SYMBOL
            0x00002190,	//	byte 0xAC	LEFTWARDS ARROW
            0x00002191,	//	byte 0xAD	UPWARDS ARROW
            0x00002192,	//	byte 0xAE	RIGHTWARDS ARROW
            0x00002193,	//	byte 0xAF	DOWNWARDS ARROW
            0x00002194,	//	byte 0xAB	LEFT RIGHT ARROW
            0x000021B5,	//	byte 0xBF	DOWNWARDS ARROW WITH CORNER LEFTWARDS
            0x000021D0,	//	byte 0xDC	LEFTWARDS DOUBLE ARROW
            0x000021D1,	//	byte 0xDD	UPWARDS DOUBLE ARROW
            0x000021D2,	//	byte 0xDE	RIGHTWARDS DOUBLE ARROW
            0x000021D3,	//	byte 0xDF	DOWNWARDS DOUBLE ARROW
            0x000021D4,	//	byte 0xDB	LEFT RIGHT DOUBLE ARROW
            0x00002200,	//	byte 0x22	FOR ALL
            0x00002202,	//	byte 0xB6	PARTIAL DIFFERENTIAL
            0x00002203,	//	byte 0x24	THERE EXISTS
            0x00002205,	//	byte 0xC6	EMPTY SET
            0x00002206,	//	byte 0x44	INCREMENT
            0x00002207,	//	byte 0xD1	NABLA
            0x00002208,	//	byte 0xCE	ELEMENT OF
            0x00002209,	//	byte 0xCF	NOT AN ELEMENT OF
            0x0000220B,	//	byte 0x27	CONTAINS AS MEMBER
            0x0000220F,	//	byte 0xD5	N-ARY PRODUCT
            0x00002211,	//	byte 0xE5	N-ARY SUMMATION
            0x00002212,	//	byte 0x2D	MINUS SIGN
            0x00002215,	//	byte 0xA4	DIVISION SLASH
            0x00002217,	//	byte 0x2A	ASTERISK OPERATOR
            0x0000221A,	//	byte 0xD6	SQUARE ROOT
            0x0000221D,	//	byte 0xB5	PROPORTIONAL TO
            0x0000221E,	//	byte 0xA5	INFINITY
            0x00002220,	//	byte 0xD0	ANGLE
            0x00002227,	//	byte 0xD9	LOGICAL AND
            0x00002228,	//	byte 0xDA	LOGICAL OR
            0x00002229,	//	byte 0xC7	INTERSECTION
            0x0000222A,	//	byte 0xC8	UNION
            0x0000222B,	//	byte 0xF2	INTEGRAL
            0x00002234,	//	byte 0x5C	THEREFORE
            0x0000223C,	//	byte 0x7E	TILDE OPERATOR
            0x00002245,	//	byte 0x40	APPROXIMATELY EQUAL TO
            0x00002248,	//	byte 0xBB	ALMOST EQUAL TO
            0x00002260,	//	byte 0xB9	NOT EQUAL TO
            0x00002261,	//	byte 0xBA	IDENTICAL TO
            0x00002264,	//	byte 0xA3	LESS-THAN OR EQUAL TO
            0x00002265,	//	byte 0xB3	GREATER-THAN OR EQUAL TO
            0x00002282,	//	byte 0xCC	SUBSET OF
            0x00002283,	//	byte 0xC9	SUPERSET OF
            0x00002284,	//	byte 0xCB	NOT A SUBSET OF
            0x00002286,	//	byte 0xCD	SUBSET OF OR EQUAL TO
            0x00002287,	//	byte 0xCA	SUPERSET OF OR EQUAL TO
            0x00002295,	//	byte 0xC5	CIRCLED PLUS
            0x00002297,	//	byte 0xC4	CIRCLED TIMES
            0x000022A5,	//	byte 0x5E	UP TACK
            0x000022C5,	//	byte 0xD7	DOT OPERATOR
            0x00002320,	//	byte 0xF3	TOP HALF INTEGRAL
            0x00002321,	//	byte 0xF5	BOTTOM HALF INTEGRAL
            0x00002329,	//	byte 0xE1	LEFT-POINTING ANGLE BRACKET
            0x0000232A,	//	byte 0xF1	RIGHT-POINTING ANGLE BRACKET
            0x000025CA,	//	byte 0xE0	LOZENGE
            0x00002660,	//	byte 0xAA	BLACK SPADE SUIT
            0x00002663,	//	byte 0xA7	BLACK CLUB SUIT
            0x00002665,	//	byte 0xA9	BLACK HEART SUIT
            0x00002666,	//	byte 0xA8	BLACK DIAMOND SUIT
            0x0000F6D9,	//	byte 0xD3	COPYRIGHT SIGN SERIF
            0x0000F6DA,	//	byte 0xD2	REGISTERED SIGN SERIF
            0x0000F6DB,	//	byte 0xD4	TRADE MARK SIGN SERIF
            0x0000F8E5,	//	byte 0x60	RADICAL EXTENDER
            0x0000F8E6,	//	byte 0xBD	VERTICAL ARROW EXTENDER
            0x0000F8E7,	//	byte 0xBE	HORIZONTAL ARROW EXTENDER
            0x0000F8E8,	//	byte 0xE2	REGISTERED SIGN SANS SERIF
            0x0000F8E9,	//	byte 0xE3	COPYRIGHT SIGN SANS SERIF
            0x0000F8EA,	//	byte 0xE4	TRADE MARK SIGN SANS SERIF
            0x0000F8EB,	//	byte 0xE6	LEFT PAREN TOP
            0x0000F8EC,	//	byte 0xE7	LEFT PAREN EXTENDER
            0x0000F8ED,	//	byte 0xE8	LEFT PAREN BOTTOM
            0x0000F8EE,	//	byte 0xE9	LEFT SQUARE BRACKET TOP
            0x0000F8EF,	//	byte 0xEA	LEFT SQUARE BRACKET EXTENDER
            0x0000F8F0,	//	byte 0xEB	LEFT SQUARE BRACKET BOTTOM
            0x0000F8F1,	//	byte 0xEC	LEFT CURLY BRACKET TOP
            0x0000F8F2,	//	byte 0xED	LEFT CURLY BRACKET MID
            0x0000F8F3,	//	byte 0xEE	LEFT CURLY BRACKET BOTTOM
            0x0000F8F4,	//	byte 0xEF	CURLY BRACKET EXTENDER
            0x0000F8F5,	//	byte 0xF4	INTEGRAL EXTENDER
            0x0000F8F6,	//	byte 0xF6	RIGHT PAREN TOP
            0x0000F8F7,	//	byte 0xF7	RIGHT PAREN EXTENDER
            0x0000F8F8,	//	byte 0xF8	RIGHT PAREN BOTTOM
            0x0000F8F9,	//	byte 0xF9	RIGHT SQUARE BRACKET TOP
            0x0000F8FA,	//	byte 0xFA	RIGHT SQUARE BRACKET EXTENDER
            0x0000F8FB,	//	byte 0xFB	RIGHT SQUARE BRACKET BOTTOM
            0x0000F8FC,	//	byte 0xFC	RIGHT CURLY BRACKET TOP
            0x0000F8FD,	//	byte 0xFD	RIGHT CURLY BRACKET MID
            0x0000F8FE,	//	byte 0xFE	RIGHT CURLY BRACKET BOTTOM
        };
        constexpr std::array<uint8_t, 194> adobesymbolencodingEncodeByte =
        {
            0x20,	//	U+0020
            0x21,	//	U+0021
            0x23,	//	U+0023
            0x25,	//	U+0025
            0x26,	//	U+0026
            0x28,	//	U+0028
            0x29,	//	U+0029
            0x2B,	//	U+002B
            0x2C,	//	U+002C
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
            0x5B,	//	U+005B
            0x5D,	//	U+005D
            0x5F,	//	U+005F
            0x7B,	//	U+007B
            0x7C,	//	U+007C
            0x7D,	//	U+007D
            0x20,	//	U+00A0
            0xD8,	//	U+00AC
            0xB0,	//	U+00B0
            0xB1,	//	U+00B1
            0x6D,	//	U+00B5
            0xB4,	//	U+00D7
            0xB8,	//	U+00F7
            0xA6,	//	U+0192
            0x41,	//	U+0391
            0x42,	//	U+0392
            0x47,	//	U+0393
            0x44,	//	U+0394
            0x45,	//	U+0395
            0x5A,	//	U+0396
            0x48,	//	U+0397
            0x51,	//	U+0398
            0x49,	//	U+0399
            0x4B,	//	U+039A
            0x4C,	//	U+039B
            0x4D,	//	U+039C
            0x4E,	//	U+039D
            0x58,	//	U+039E
            0x4F,	//	U+039F
            0x50,	//	U+03A0
            0x52,	//	U+03A1
            0x53,	//	U+03A3
            0x54,	//	U+03A4
            0x55,	//	U+03A5
            0x46,	//	U+03A6
            0x43,	//	U+03A7
            0x59,	//	U+03A8
            0x57,	//	U+03A9
            0x61,	//	U+03B1
            0x62,	//	U+03B2
            0x67,	//	U+03B3
            0x64,	//	U+03B4
            0x65,	//	U+03B5
            0x7A,	//	U+03B6
            0x68,	//	U+03B7
            0x71,	//	U+03B8
            0x69,	//	U+03B9
            0x6B,	//	U+03BA
            0x6C,	//	U+03BB
            0x6D,	//	U+03BC
            0x6E,	//	U+03BD
            0x78,	//	U+03BE
            0x6F,	//	U+03BF
            0x70,	//	U+03C0
            0x72,	//	U+03C1
            0x56,	//	U+03C2
            0x73,	//	U+03C3
            0x74,	//	U+03C4
            0x75,	//	U+03C5
            0x66,	//	U+03C6
            0x63,	//	U+03C7
            0x79,	//	U+03C8
            0x77,	//	U+03C9
            0x4A,	//	U+03D1
            0xA1,	//	U+03D2
            0x6A,	//	U+03D5
            0x76,	//	U+03D6
            0xB7,	//	U+2022
            0xBC,	//	U+2026
            0xA2,	//	U+2032
            0xB2,	//	U+2033
            0xA4,	//	U+2044
            0xA0,	//	U+20AC
            0xC1,	//	U+2111
            0xC3,	//	U+2118
            0xC2,	//	U+211C
            0x57,	//	U+2126
            0xC0,	//	U+2135
            0xAC,	//	U+2190
            0xAD,	//	U+2191
            0xAE,	//	U+2192
            0xAF,	//	U+2193
            0xAB,	//	U+2194
            0xBF,	//	U+21B5
            0xDC,	//	U+21D0
            0xDD,	//	U+21D1
            0xDE,	//	U+21D2
            0xDF,	//	U+21D3
            0xDB,	//	U+21D4
            0x22,	//	U+2200
            0xB6,	//	U+2202
            0x24,	//	U+2203
            0xC6,	//	U+2205
            0x44,	//	U+2206
            0xD1,	//	U+2207
            0xCE,	//	U+2208
            0xCF,	//	U+2209
            0x27,	//	U+220B
            0xD5,	//	U+220F
            0xE5,	//	U+2211
            0x2D,	//	U+2212
            0xA4,	//	U+2215
            0x2A,	//	U+2217
            0xD6,	//	U+221A
            0xB5,	//	U+221D
            0xA5,	//	U+221E
            0xD0,	//	U+2220
            0xD9,	//	U+2227
            0xDA,	//	U+2228
            0xC7,	//	U+2229
            0xC8,	//	U+222A
            0xF2,	//	U+222B
            0x5C,	//	U+2234
            0x7E,	//	U+223C
            0x40,	//	U+2245
            0xBB,	//	U+2248
            0xB9,	//	U+2260
            0xBA,	//	U+2261
            0xA3,	//	U+2264
            0xB3,	//	U+2265
            0xCC,	//	U+2282
            0xC9,	//	U+2283
            0xCB,	//	U+2284
            0xCD,	//	U+2286
            0xCA,	//	U+2287
            0xC5,	//	U+2295
            0xC4,	//	U+2297
            0x5E,	//	U+22A5
            0xD7,	//	U+22C5
            0xF3,	//	U+2320
            0xF5,	//	U+2321
            0xE1,	//	U+2329
            0xF1,	//	U+232A
            0xE0,	//	U+25CA
            0xAA,	//	U+2660
            0xA7,	//	U+2663
            0xA9,	//	U+2665
            0xA8,	//	U+2666
            0xD3,	//	U+F6D9
            0xD2,	//	U+F6DA
            0xD4,	//	U+F6DB
            0x60,	//	U+F8E5
            0xBD,	//	U+F8E6
            0xBE,	//	U+F8E7
            0xE2,	//	U+F8E8
            0xE3,	//	U+F8E9
            0xE4,	//	U+F8EA
            0xE6,	//	U+F8EB
            0xE7,	//	U+F8EC
            0xE8,	//	U+F8ED
            0xE9,	//	U+F8EE
            0xEA,	//	U+F8EF
            0xEB,	//	U+F8F0
            0xEC,	//	U+F8F1
            0xED,	//	U+F8F2
            0xEE,	//	U+F8F3
            0xEF,	//	U+F8F4
            0xF4,	//	U+F8F5
            0xF6,	//	U+F8F6
            0xF7,	//	U+F8F7
            0xF8,	//	U+F8F8
            0xF9,	//	U+F8F9
            0xFA,	//	U+F8FA
            0xFB,	//	U+F8FB
            0xFC,	//	U+F8FC
            0xFD,	//	U+F8FD
            0xFE,	//	U+F8FE
        };
    }
}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_ADOBESYMBOLENCODING
