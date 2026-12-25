// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/strings/strings.md

#ifndef QOR_PP_H_TEXT_STRINGS_STRINGS
#define QOR_PP_H_TEXT_STRINGS_STRINGS

#include "../codec/codepages.h"
#include "simplestring.h"

namespace qor{
    typedef SimpleString< char32_t > UCS4String;
    typedef SimpleString< char16_t > UCS2String;
    typedef SimpleString< char > ASCIIString;
    /*if you extend this set of specializations you also need to override 
    encoding_of 
    to declare a CodePage for the character type e.g.

    template<>
    struct encoding_of< char64_t >
    {
        typedef UTF64CodePage CodePageT;
    };
    typdef SimpleString< char64_t > UCS8String;
    */
}//qor

#include "localstring.h"

namespace qor{
    typedef LocalString< char8_t, Mib::ISOLatin1 > ISOLatin1String;
    typedef LocalString< char8_t, Mib::ISOLatin2 > ISOLatin2String;
    typedef LocalString< char8_t, Mib::ISOLatin3 > ISOLatin3String;
    typedef LocalString< char8_t, Mib::ISOLatin4 > ISOLatin4String;
    typedef LocalString< char8_t, Mib::ISOLatin15 > ISOLatin15String;
    typedef LocalString< char16_t, Mib::UTF16LE > UTF16LEString;
    typedef LocalString< char8_t, Mib::EUCKR > EUCKRString;
    typedef LocalString< char8_t, Mib::UTF7 > UTF7String;
    typedef LocalString< char8_t, Mib::ISOLatinCyrillic > ISOLatinCyrillicString;
    typedef LocalString< char8_t, Mib::ISOLatinArabic > ISOLatinArabicString;
    typedef LocalString< char8_t, Mib::ISOLatinGreek > ISOLatinGreekString;
    typedef LocalString< char8_t, Mib::ISOLatinHebrew > ISOLatinHebrewString;
    typedef LocalString< char8_t, Mib::ISOLatin5 > ISOLatin5String;
    typedef LocalString< char8_t, Mib::ISOLatin6 > ISOLatin6String;
    typedef LocalString< char8_t, Mib::ISOLatin13 > ISOLatin13String;
    typedef LocalString< char8_t, Mib::ISOLatin14 > ISOLatin14String;
    typedef LocalString< char8_t, Mib::ISOLatin16 > ISOLatin16String;
    typedef LocalString< char8_t, Mib::Windows1250 > Windows1250String;
    typedef LocalString< char8_t, Mib::Windows1251 > Windows1251String;
    typedef LocalString< char8_t, Mib::Windows1252 > Windows1252String;
    typedef LocalString< char8_t, Mib::Windows1253 > Windows1253String;
    typedef LocalString< char8_t, Mib::Windows1254 > Windows1254String;
    typedef LocalString< char8_t, Mib::Windows1255 > Windows1255String;
    typedef LocalString< char8_t, Mib::Windows1256 > Windows1256String;
    typedef LocalString< char8_t, Mib::Windows1257 > Windows1257String;
    typedef LocalString< char8_t, Mib::Windows1258 > Windows1258String;
    typedef LocalString< char8_t, Mib::Windows874 > Windows874String;
    typedef LocalString< char8_t, Mib::KOI8R > KOI8RString;
    typedef LocalString< char8_t, Mib::KOI8U > KOI8UString;
    typedef LocalString< char8_t, Mib::Macintosh > MacintoshString;
    typedef LocalString< char8_t, Mib::TIS620 > TIS620String;
    typedef LocalString< char8_t, Mib::PTCP154 > PTCP154String;
    typedef LocalString< char8_t, Mib::VISCII > VISCIIString;
    typedef LocalString< char8_t, Mib::DECMCS > DECMCSString;
    typedef LocalString< char16_t, Mib::UTF16BE > UTF16BEString;
    typedef LocalString< char32_t, Mib::UTF32BE > UTF32BEString;
    typedef LocalString< char32_t, Mib::UTF32LE > UTF32LEString;
    typedef LocalString< char16_t, Mib::Unicode11 > Unicode11String;
    typedef LocalString< char16_t, Mib::UnicodeASCII > UnicodeASCIIString;
    typedef LocalString< char16_t, Mib::UnicodeLatin1 > UnicodeLatin1String;
    typedef LocalString< char16_t, Mib::UnicodeJapanese > UnicodeJapaneseString;
    typedef LocalString< char8_t, Mib::CESU8 > CESU8String;
    typedef LocalString< char8_t, Mib::Unicode11UTF7 > Unicode11UTF7String;
    typedef LocalString< char8_t, Mib::UTF7IMAP > UTF7IMAPString;
    typedef LocalString< char8_t, Mib::ShiftJIS > ShiftJISString;
    typedef LocalString< char8_t, Mib::Windows31J > Windows31JString;
    typedef LocalString< char8_t, Mib::EUCPkdFmtJapanese > EUCJPString;
    typedef LocalString< char8_t, Mib::EUCFixWidJapanese > EUCFixWidJapaneseString;
    typedef LocalString< char8_t, Mib::KSC56011987 > KSC56011987String;
    typedef LocalString< char8_t, Mib::Big5 > Big5String;
    typedef LocalString< char8_t, Mib::ISO58GB231280 > GB231280String;
    typedef LocalString< char8_t, Mib::GB2312 > GB2312String;
    typedef LocalString< char8_t, Mib::GBK > GBKString;
    typedef LocalString< char8_t, Mib::GB18030 > GB18030String;
    typedef LocalString< char8_t, Mib::VIQR > VIQRString;
    //Add types for additional code page support here
}//qor

#include "codestring.h"
#include "utf8string.h"
#include "utf16string.h"

namespace qor{
    typedef UTF16String WindowsString;
    typedef UTF8String String;    
    typedef typename String::CharT Char;
}

namespace std
{
    template<typename charT>
    struct hash< qor::SimpleString< charT > >
    {
        size_t operator()(const qor::SimpleString< charT >& str) const
        {
            return qor::HashCodePoints(str);
        }
    };

    template<typename C>
    struct hash< qor::CodeString< C > >
    {
        size_t operator()(const qor::CodeString< C >& str) const
        {
            return qor::HashCodePoints(str);
        }
    };

    template<typename C, qor::Mib M>
    struct hash< qor::LocalString< C, M > >
    {
        size_t operator()(const qor::LocalString< C, M >& str) const
        {
            return qor::HashCodePoints(str);
        }
    };

    template<>
    struct hash< qor::UTF8String >
    {
        size_t operator()(const qor::UTF8String& str) const
        {
            return qor::HashCodePoints(str);
        }
    };

    template<>
    struct hash< qor::UTF16String >
    {
        size_t operator()(const qor::UTF16String& str) const
        {
            return qor::HashCodePoints(str);
        }
    };
}

#endif//QOR_PP_H_TEXT_STRINGS_STRINGS
