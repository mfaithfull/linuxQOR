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
    typedef LocalString< char8_t, Mib::IBM437 > IBM437String;
    typedef LocalString< char8_t, Mib::IBM850 > IBM850String;
    typedef LocalString< char8_t, Mib::IBM852 > IBM852String;
    typedef LocalString< char8_t, Mib::IBM855 > IBM855String;
    typedef LocalString< char8_t, Mib::IBM862 > IBM862String;
    typedef LocalString< char8_t, Mib::IBM866 > IBM866String;
    typedef LocalString< char8_t, Mib::IBM857 > IBM857String;
    typedef LocalString< char8_t, Mib::PC8Turkish > PC8TurkishString;
    typedef LocalString< char8_t, Mib::IBM860 > IBM860String;
    typedef LocalString< char8_t, Mib::IBM861 > IBM861String;
    typedef LocalString< char8_t, Mib::IBM863 > IBM863String;
    typedef LocalString< char8_t, Mib::IBM864 > IBM864String;
    typedef LocalString< char8_t, Mib::IBM865 > IBM865String;
    typedef LocalString< char8_t, Mib::PC8DanishNorwegian > PC8DanishNorwegianString;
    typedef LocalString< char8_t, Mib::IBM869 > IBM869String;
    typedef LocalString< char8_t, Mib::IBM775 > IBM775String;
    typedef LocalString< char8_t, Mib::IBM037 > IBM037String;
    typedef LocalString< char8_t, Mib::IBM424 > IBM424String;
    typedef LocalString< char8_t, Mib::IBM500 > IBM500String;
    typedef LocalString< char8_t, Mib::IBM1026 > IBM1026String;
    typedef LocalString< char8_t, Mib::AdobeStandardEncoding > AdobeStandardEncodingString;
    typedef LocalString< char8_t, Mib::AdobeSymbolEncoding > AdobeSymbolEncodingString;
    typedef LocalString< char8_t, Mib::IBM038 > IBM038String;
    typedef LocalString< char8_t, Mib::IBM273 > IBM273String;
    typedef LocalString< char8_t, Mib::IBM274 > IBM274String;
    typedef LocalString< char8_t, Mib::IBM275 > IBM275String;
    typedef LocalString< char8_t, Mib::IBM277 > IBM277String;
    typedef LocalString< char8_t, Mib::IBM278 > IBM278String;
    typedef LocalString< char8_t, Mib::IBM280 > IBM280String;
    typedef LocalString< char8_t, Mib::IBM281 > IBM281String;
    typedef LocalString< char8_t, Mib::IBM284 > IBM284String;
    typedef LocalString< char8_t, Mib::IBM285 > IBM285String;
    typedef LocalString< char8_t, Mib::IBM290 > IBM290String;
    typedef LocalString< char8_t, Mib::IBM297 > IBM297String;
    typedef LocalString< char8_t, Mib::IBM420 > IBM420String;
    typedef LocalString< char8_t, Mib::IBM423 > IBM423String;
    typedef LocalString< char8_t, Mib::IBM851 > IBM851String;
    typedef LocalString< char8_t, Mib::IBM868 > IBM868String;
    typedef LocalString< char8_t, Mib::IBM870 > IBM870String;
    typedef LocalString< char8_t, Mib::IBM871 > IBM871String;
    typedef LocalString< char8_t, Mib::IBM880 > IBM880String;
    typedef LocalString< char8_t, Mib::IBM891 > IBM891String;
    typedef LocalString< char8_t, Mib::IBM903 > IBM903String;
    typedef LocalString< char8_t, Mib::IBM904 > IBM904String;
    typedef LocalString< char8_t, Mib::IBM905 > IBM905String;
    typedef LocalString< char8_t, Mib::IBM918 > IBM918String;
    typedef LocalString< char8_t, Mib::EBCDICATDE > EBCDICATDEString;
    typedef LocalString< char8_t, Mib::EBCDICATDEA > EBCDICATDEAString;
    typedef LocalString< char8_t, Mib::EBCDICCAFR > EBCDICCAFRString;
    typedef LocalString< char8_t, Mib::EBCDICDKNO > EBCDICDKNOString;
    typedef LocalString< char8_t, Mib::EBCDICDKNOA > EBCDICDKNOAString;
    typedef LocalString< char8_t, Mib::EBCDICFISE > EBCDICFISEString;
    typedef LocalString< char8_t, Mib::EBCDICFISEA > EBCDICFISEAString;
    typedef LocalString< char8_t, Mib::EBCDICFR > EBCDICFRString;
    typedef LocalString< char8_t, Mib::EBCDICIT > EBCDICITString;
    typedef LocalString< char8_t, Mib::EBCDICPT > EBCDICPTString;
    typedef LocalString< char8_t, Mib::EBCDICES > EBCDICESString;
    typedef LocalString< char8_t, Mib::EBCDICESA > EBCDICESAString;
    typedef LocalString< char8_t, Mib::EBCDICESS > EBCDICESSString;
    typedef LocalString< char8_t, Mib::EBCDICUK > EBCDICUKString;
    typedef LocalString< char8_t, Mib::EBCDICUS > EBCDICUSString;
    typedef LocalString< char8_t, Mib::IBM00924 > IBM00924String;
    typedef LocalString< char8_t, Mib::IBM01140 > IBM01140String;
    typedef LocalString< char8_t, Mib::IBM01141 > IBM01141String;
    typedef LocalString< char8_t, Mib::IBM01142 > IBM01142String;
    typedef LocalString< char8_t, Mib::IBM01143 > IBM01143String;
    typedef LocalString< char8_t, Mib::IBM01144 > IBM01144String;
    typedef LocalString< char8_t, Mib::IBM01145 > IBM01145String;
    typedef LocalString< char8_t, Mib::IBM01146 > IBM01146String;
    typedef LocalString< char8_t, Mib::IBM01147 > IBM01147String;
    typedef LocalString< char8_t, Mib::IBM01148 > IBM01148String;
    typedef LocalString< char8_t, Mib::IBM01149 > IBM01149String;
    typedef LocalString< char8_t, Mib::IBM1047 > IBM1047String;
    typedef LocalString< char8_t, Mib::IBM00858 > IBM00858String;
    typedef LocalString< char8_t, Mib::HPRoman8 > HPRoman8String;
    typedef LocalString< char8_t, Mib::ISOTextComm > ISOTextCommString;
    typedef LocalString< char8_t, Mib::ISO4UnitedKingdom > ISO4UnitedKingdomString;
    typedef LocalString< char8_t, Mib::ISO11SwedishForNames > ISO11SwedishForNamesString;
    typedef LocalString< char8_t, Mib::ISO15Italian > ISO15ItalianString;
    typedef LocalString< char8_t, Mib::ISO17Spanish > ISO17SpanishString;
    typedef LocalString< char8_t, Mib::ISO21German > ISO21GermanString;
    typedef LocalString< char8_t, Mib::ISO60Norwegian1 > ISO60Norwegian1String;
    typedef LocalString< char8_t, Mib::ISO69French > ISO69FrenchString;
    typedef LocalString< char8_t, Mib::ISO646basic1983 > ISO646basic1983String;
    typedef LocalString< char8_t, Mib::ISO2IntlRefVersion > ISO2IntlRefVersionString;
    typedef LocalString< char8_t, Mib::NATSSEFI > NATSSEFIString;
    typedef LocalString< char8_t, Mib::NATSDANO > NATSDANOString;
    typedef LocalString< char8_t, Mib::ISO10Swedish > ISO10SwedishString;
    typedef LocalString< char8_t, Mib::ISO14JISC6220ro > ISO14JISC6220roString;
    typedef LocalString< char8_t, Mib::ISO16Portuguese > ISO16PortugueseString;
    typedef LocalString< char8_t, Mib::ISO18Greek7Old > ISO18Greek7OldString;
    typedef LocalString< char8_t, Mib::ISO19LatinGreek > ISO19LatinGreekString;
    typedef LocalString< char8_t, Mib::ISO25French > ISO25FrenchString;
    typedef LocalString< char8_t, Mib::ISO27LatinGreek1 > ISO27LatinGreek1String;
    typedef LocalString< char8_t, Mib::ISO5427Cyrillic > ISO5427CyrillicString;
    typedef LocalString< char8_t, Mib::ISO49INIS > ISO49INISString;
    typedef LocalString< char8_t, Mib::ISO50INIS8 > ISO50INIS8String;
    typedef LocalString< char8_t, Mib::ISO51INISCyrillic > ISO51INISCyrillicString;
    typedef LocalString< char8_t, Mib::ISO54271981 > ISO54271981String;
    typedef LocalString< char8_t, Mib::ISO5428Greek > ISO5428GreekString;
    typedef LocalString< char8_t, Mib::ISO57GB1988 > ISO57GB1988String;
    typedef LocalString< char8_t, Mib::ISO61Norwegian2 > ISO61Norwegian2String;
    typedef LocalString< char8_t, Mib::ISO84Portuguese2 > ISO84Portuguese2String;
    typedef LocalString< char8_t, Mib::ISO85Spanish2 > ISO85Spanish2String;
    typedef LocalString< char8_t, Mib::ISO86Hungarian > ISO86HungarianString;
    typedef LocalString< char8_t, Mib::ISO88Greek7 > ISO88Greek7String;
    typedef LocalString< char8_t, Mib::ISO89ASMO449 > ISO89ASMO449String;
    typedef LocalString< char8_t, Mib::ISO90 > ISO90String;
    typedef LocalString< char8_t, Mib::ISO111ECMACyrillic > ISO111ECMACyrillicString;
    typedef LocalString< char8_t, Mib::ISO121Canadian1 > ISO121Canadian1String;
    typedef LocalString< char8_t, Mib::ISO122Canadian2 > ISO122Canadian2String;
    typedef LocalString< char8_t, Mib::ISO123CSAZ24341985gr > ISO123CSAZ24341985grString;
    typedef LocalString< char8_t, Mib::ISO128T101G2 > ISO128T101G2String;
    typedef LocalString< char8_t, Mib::ISO139CSN369103 > ISO139CSN369103String;
    typedef LocalString< char8_t, Mib::ISO141JUSIB1002 > ISO141JUSIB1002String;
    typedef LocalString< char8_t, Mib::ISO143IECP271 > ISO143IECP271String;
    typedef LocalString< char8_t, Mib::ISO146Serbian > ISO146SerbianString;
    typedef LocalString< char8_t, Mib::ISO147Macedonian > ISO147MacedonianString;
    typedef LocalString< char8_t, Mib::ISO150GreekCCITT > ISO150GreekCCITTString;
    typedef LocalString< char8_t, Mib::ISO151Cuba > ISO151CubaString;
    typedef LocalString< char8_t, Mib::ISO6937Add > ISO6937AddString;
    typedef LocalString< char8_t, Mib::ISO153GOST1976874 > ISO153GOST1976874String;
    typedef LocalString< char8_t, Mib::ISO8859Supp > ISO8859SuppString;
    typedef LocalString< char8_t, Mib::ISO158Lap > ISO158LapString;
    typedef LocalString< char8_t, Mib::ISO646Danish > ISO646DanishString;
    typedef LocalString< char8_t, Mib::USDK > USDKString;
    typedef LocalString< char8_t, Mib::DKUS > DKUSString;
    typedef LocalString< char8_t, Mib::KSC5636 > KSC5636String;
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

