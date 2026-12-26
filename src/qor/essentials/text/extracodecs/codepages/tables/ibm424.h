// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/tables/ibm424.md
// GENERATED FILE - DO NOT EDIT.
// Regenerate with tools/codepage-tables/gen_codepage_tables.py --family ibm424 --source <source>.
// Source: IBM EBCDIC CP424 (Hebrew) to Unicode table v1.0, Unicode, Inc. public MAPPINGS (VENDORS/MISC), https://www.unicode.org/Public/MAPPINGS/VENDORS/MISC/CP424.TXT, retrieved 25 Dec 2026.
// Source caveat: byte 0x00 (U+0000) is excluded - it collides with the zero unmapped marker used by the table machinery, so NUL stays unmapped even though the source defines it; bytes 0x70, 0x72, 0x73, 0x75, 0x76, 0x77, 0x80, 0x8C, 0x8D, 0x8E, 0x9A, 0x9B, 0x9C, 0x9E, 0xAA-0xAE, 0xCB-0xCF, 0xDB-0xDF, 0xEB-0xEF and 0xFB-0xFE are UNDEFINED in the source and stay unmapped; the remaining 217 entries are injective.
// Licence: Unicode, Inc. grants the right to freely use the information supplied in this file in the creation of products supporting the Unicode Standard, and to make copies in any form for internal or external distribution as long as this notice remains attached (terms of use: http://www.unicode.org/terms_of_use.html) - check recorded 25 Dec 2026 (CP-6 gate).

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_IBM424
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_IBM424

#include <stdint.h>
#include <array>

namespace qor
{
    namespace tables
    {
        constexpr std::array<uint32_t, 0x100> ibm424ByteToCodePoint =
        {
            0x00000000,	//	<unmapped>
            0x00000001,	//	START OF HEADING
            0x00000002,	//	START OF TEXT
            0x00000003,	//	END OF TEXT
            0x0000009C,	//	SELECT
            0x00000009,	//	HORIZONTAL TABULATION
            0x00000086,	//	REQUIRED NEW LINE
            0x0000007F,	//	DELETE
            0x00000097,	//	GRAPHIC ESCAPE
            0x0000008D,	//	SUPERSCRIPT
            0x0000008E,	//	REPEAT
            0x0000000B,	//	VERTICAL TABULATION
            0x0000000C,	//	FORM FEED
            0x0000000D,	//	CARRIAGE RETURN
            0x0000000E,	//	SHIFT OUT
            0x0000000F,	//	SHIFT IN
            0x00000010,	//	DATA LINK ESCAPE
            0x00000011,	//	DEVICE CONTROL ONE
            0x00000012,	//	DEVICE CONTROL TWO
            0x00000013,	//	DEVICE CONTROL THREE
            0x0000009D,	//	RESTORE/ENABLE PRESENTATION
            0x00000085,	//	NEW LINE
            0x00000008,	//	BACKSPACE
            0x00000087,	//	PROGRAM OPERATOR COMMUNICATION
            0x00000018,	//	CANCEL
            0x00000019,	//	END OF MEDIUM
            0x00000092,	//	UNIT BACK SPACE
            0x0000008F,	//	CUSTOMER USE ONE
            0x0000001C,	//	FILE SEPARATOR
            0x0000001D,	//	GROUP SEPARATOR
            0x0000001E,	//	RECORD SEPARATOR
            0x0000001F,	//	UNIT SEPARATOR
            0x00000080,	//	DIGIT SELECT
            0x00000081,	//	START OF SIGNIFICANCE
            0x00000082,	//	FIELD SEPARATOR
            0x00000083,	//	WORD UNDERSCORE
            0x00000084,	//	BYPASS OR INHIBIT PRESENTATION
            0x0000000A,	//	LINE FEED
            0x00000017,	//	END OF TRANSMISSION BLOCK
            0x0000001B,	//	ESCAPE
            0x00000088,	//	SET ATTRIBUTE
            0x00000089,	//	START FIELD EXTENDED
            0x0000008A,	//	SET MODE OR SWITCH
            0x0000008B,	//	CONTROL SEQUENCE PREFIX
            0x0000008C,	//	MODIFY FIELD ATTRIBUTE
            0x00000005,	//	ENQUIRY
            0x00000006,	//	ACKNOWLEDGE
            0x00000007,	//	BELL
            0x00000090,	//	<reserved>
            0x00000091,	//	<reserved>
            0x00000016,	//	SYNCHRONOUS IDLE
            0x00000093,	//	INDEX RETURN
            0x00000094,	//	PRESENTATION POSITION
            0x00000095,	//	TRANSPARENT
            0x00000096,	//	NUMERIC BACKSPACE
            0x00000004,	//	END OF TRANSMISSION
            0x00000098,	//	SUBSCRIPT
            0x00000099,	//	INDENT TABULATION
            0x0000009A,	//	REVERSE FORM FEED
            0x0000009B,	//	CUSTOMER USE THREE
            0x00000014,	//	DEVICE CONTROL FOUR
            0x00000015,	//	NEGATIVE ACKNOWLEDGE
            0x0000009E,	//	<reserved>
            0x0000001A,	//	SUBSTITUTE
            0x00000020,	//	SPACE
            0x000005D0,	//	HEBREW LETTER ALEF
            0x000005D1,	//	HEBREW LETTER BET
            0x000005D2,	//	HEBREW LETTER GIMEL
            0x000005D3,	//	HEBREW LETTER DALET
            0x000005D4,	//	HEBREW LETTER HE
            0x000005D5,	//	HEBREW LETTER VAV
            0x000005D6,	//	HEBREW LETTER ZAYIN
            0x000005D7,	//	HEBREW LETTER HET
            0x000005D8,	//	HEBREW LETTER TET
            0x000000A2,	//	CENT SIGN
            0x0000002E,	//	FULL STOP
            0x0000003C,	//	LESS-THAN SIGN
            0x00000028,	//	LEFT PARENTHESIS
            0x0000002B,	//	PLUS SIGN
            0x0000007C,	//	VERTICAL LINE
            0x00000026,	//	AMPERSAND
            0x000005D9,	//	HEBREW LETTER YOD
            0x000005DA,	//	HEBREW LETTER FINAL KAF
            0x000005DB,	//	HEBREW LETTER KAF
            0x000005DC,	//	HEBREW LETTER LAMED
            0x000005DD,	//	HEBREW LETTER FINAL MEM
            0x000005DE,	//	HEBREW LETTER MEM
            0x000005DF,	//	HEBREW LETTER FINAL NUN
            0x000005E0,	//	HEBREW LETTER NUN
            0x000005E1,	//	HEBREW LETTER SAMEKH
            0x00000021,	//	EXCLAMATION MARK
            0x00000024,	//	DOLLAR SIGN
            0x0000002A,	//	ASTERISK
            0x00000029,	//	RIGHT PARENTHESIS
            0x0000003B,	//	SEMICOLON
            0x000000AC,	//	NOT SIGN
            0x0000002D,	//	HYPHEN-MINUS
            0x0000002F,	//	SOLIDUS
            0x000005E2,	//	HEBREW LETTER AYIN
            0x000005E3,	//	HEBREW LETTER FINAL PE
            0x000005E4,	//	HEBREW LETTER PE
            0x000005E5,	//	HEBREW LETTER FINAL TSADI
            0x000005E6,	//	HEBREW LETTER TSADI
            0x000005E7,	//	HEBREW LETTER QOF
            0x000005E8,	//	HEBREW LETTER RESH
            0x000005E9,	//	HEBREW LETTER SHIN
            0x000000A6,	//	BROKEN BAR
            0x0000002C,	//	COMMA
            0x00000025,	//	PERCENT SIGN
            0x0000005F,	//	LOW LINE
            0x0000003E,	//	GREATER-THAN SIGN
            0x0000003F,	//	QUESTION MARK
            0x00000000,	//	<unmapped>
            0x000005EA,	//	HEBREW LETTER TAV
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x000000A0,	//	NO-BREAK SPACE
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00002017,	//	DOUBLE LOW LINE
            0x00000060,	//	GRAVE ACCENT
            0x0000003A,	//	COLON
            0x00000023,	//	NUMBER SIGN
            0x00000040,	//	COMMERCIAL AT
            0x00000027,	//	APOSTROPHE
            0x0000003D,	//	EQUALS SIGN
            0x00000022,	//	QUOTATION MARK
            0x00000000,	//	<unmapped>
            0x00000061,	//	LATIN SMALL LETTER A
            0x00000062,	//	LATIN SMALL LETTER B
            0x00000063,	//	LATIN SMALL LETTER C
            0x00000064,	//	LATIN SMALL LETTER D
            0x00000065,	//	LATIN SMALL LETTER E
            0x00000066,	//	LATIN SMALL LETTER F
            0x00000067,	//	LATIN SMALL LETTER G
            0x00000068,	//	LATIN SMALL LETTER H
            0x00000069,	//	LATIN SMALL LETTER I
            0x000000AB,	//	LEFT-POINTING DOUBLE ANGLE QUOTATION MARK
            0x000000BB,	//	RIGHT-POINTING DOUBLE ANGLE QUOTATION MARK
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x000000B1,	//	PLUS-MINUS SIGN
            0x000000B0,	//	DEGREE SIGN
            0x0000006A,	//	LATIN SMALL LETTER J
            0x0000006B,	//	LATIN SMALL LETTER K
            0x0000006C,	//	LATIN SMALL LETTER L
            0x0000006D,	//	LATIN SMALL LETTER M
            0x0000006E,	//	LATIN SMALL LETTER N
            0x0000006F,	//	LATIN SMALL LETTER O
            0x00000070,	//	LATIN SMALL LETTER P
            0x00000071,	//	LATIN SMALL LETTER Q
            0x00000072,	//	LATIN SMALL LETTER R
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x000000B8,	//	CEDILLA
            0x00000000,	//	<unmapped>
            0x000000A4,	//	CURRENCY SIGN
            0x000000B5,	//	MICRO SIGN
            0x0000007E,	//	TILDE
            0x00000073,	//	LATIN SMALL LETTER S
            0x00000074,	//	LATIN SMALL LETTER T
            0x00000075,	//	LATIN SMALL LETTER U
            0x00000076,	//	LATIN SMALL LETTER V
            0x00000077,	//	LATIN SMALL LETTER W
            0x00000078,	//	LATIN SMALL LETTER X
            0x00000079,	//	LATIN SMALL LETTER Y
            0x0000007A,	//	LATIN SMALL LETTER Z
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x000000AE,	//	REGISTERED SIGN
            0x0000005E,	//	CIRCUMFLEX ACCENT
            0x000000A3,	//	POUND SIGN
            0x000000A5,	//	YEN SIGN
            0x000000B7,	//	MIDDLE DOT
            0x000000A9,	//	COPYRIGHT SIGN
            0x000000A7,	//	SECTION SIGN
            0x000000B6,	//	PILCROW SIGN
            0x000000BC,	//	VULGAR FRACTION ONE QUARTER
            0x000000BD,	//	VULGAR FRACTION ONE HALF
            0x000000BE,	//	VULGAR FRACTION THREE QUARTERS
            0x0000005B,	//	LEFT SQUARE BRACKET
            0x0000005D,	//	RIGHT SQUARE BRACKET
            0x000000AF,	//	MACRON
            0x000000A8,	//	DIAERESIS
            0x000000B4,	//	ACUTE ACCENT
            0x000000D7,	//	MULTIPLICATION SIGN
            0x0000007B,	//	LEFT CURLY BRACKET
            0x00000041,	//	LATIN CAPITAL LETTER A
            0x00000042,	//	LATIN CAPITAL LETTER B
            0x00000043,	//	LATIN CAPITAL LETTER C
            0x00000044,	//	LATIN CAPITAL LETTER D
            0x00000045,	//	LATIN CAPITAL LETTER E
            0x00000046,	//	LATIN CAPITAL LETTER F
            0x00000047,	//	LATIN CAPITAL LETTER G
            0x00000048,	//	LATIN CAPITAL LETTER H
            0x00000049,	//	LATIN CAPITAL LETTER I
            0x000000AD,	//	SOFT HYPHEN
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x0000007D,	//	RIGHT CURLY BRACKET
            0x0000004A,	//	LATIN CAPITAL LETTER J
            0x0000004B,	//	LATIN CAPITAL LETTER K
            0x0000004C,	//	LATIN CAPITAL LETTER L
            0x0000004D,	//	LATIN CAPITAL LETTER M
            0x0000004E,	//	LATIN CAPITAL LETTER N
            0x0000004F,	//	LATIN CAPITAL LETTER O
            0x00000050,	//	LATIN CAPITAL LETTER P
            0x00000051,	//	LATIN CAPITAL LETTER Q
            0x00000052,	//	LATIN CAPITAL LETTER R
            0x000000B9,	//	SUPERSCRIPT ONE
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x0000005C,	//	REVERSE SOLIDUS
            0x000000F7,	//	DIVISION SIGN
            0x00000053,	//	LATIN CAPITAL LETTER S
            0x00000054,	//	LATIN CAPITAL LETTER T
            0x00000055,	//	LATIN CAPITAL LETTER U
            0x00000056,	//	LATIN CAPITAL LETTER V
            0x00000057,	//	LATIN CAPITAL LETTER W
            0x00000058,	//	LATIN CAPITAL LETTER X
            0x00000059,	//	LATIN CAPITAL LETTER Y
            0x0000005A,	//	LATIN CAPITAL LETTER Z
            0x000000B2,	//	SUPERSCRIPT TWO
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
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
            0x000000B3,	//	SUPERSCRIPT THREE
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x00000000,	//	<unmapped>
            0x0000009F,	//	EIGHT ONES
        };
    }
}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_TABLES_IBM424
