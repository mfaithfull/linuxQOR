// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/qor_codec.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"
#include "codepages.h"
#include "codepageregentry.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Codec Module", qor_pp_module_ver_string );

	static qor::CCodePage sCCodePage;
	static qor::ASCIICodePage sASCIICodePage;
	static qor::UTF16CodePage sUTF16CodePage;
	static qor::UTF32CodePage sUTF32CodePage;
	static qor::ISOLatin1CodePage sISOLatin1CodePage;
	static qor::UTF8CodePage sUTF8CodePage;
	static qor::ISOLatin2CodePage sISOLatin2CodePage;
	static qor::ISO8859_3CodePage sISO8859_3CodePage;
	static qor::ISO8859_4CodePage sISO8859_4CodePage;
	static qor::ISOLatin15CodePage sISOLatin15CodePage;
	static qor::UTF16LECodePage sUTF16LECodePage;
	static qor::EUCKRCodePage sEUCKRCodePage;
	static qor::UTF7CodePage sUTF7CodePage;
	static qor::ISOLatinCyrillicCodePage sISOLatinCyrillicCodePage;
	static qor::ISOLatinArabicCodePage sISOLatinArabicCodePage;
	static qor::ISOLatinGreekCodePage sISOLatinGreekCodePage;
	static qor::ISOLatinHebrewCodePage sISOLatinHebrewCodePage;
	static qor::ISOLatin5CodePage sISOLatin5CodePage;
	static qor::ISOLatin6CodePage sISOLatin6CodePage;
	static qor::ISOLatin13CodePage sISOLatin13CodePage;
	static qor::ISOLatin14CodePage sISOLatin14CodePage;
	static qor::ISOLatin16CodePage sISOLatin16CodePage;
	static qor::Windows1250CodePage sWindows1250CodePage;
	static qor::Windows1251CodePage sWindows1251CodePage;
	static qor::Windows1252CodePage sWindows1252CodePage;
	static qor::Windows1253CodePage sWindows1253CodePage;
	static qor::Windows1254CodePage sWindows1254CodePage;
	static qor::Windows1255CodePage sWindows1255CodePage;
	static qor::Windows1256CodePage sWindows1256CodePage;
	static qor::Windows1257CodePage sWindows1257CodePage;
	static qor::Windows1258CodePage sWindows1258CodePage;
	static qor::Windows874CodePage sWindows874CodePage;
	static qor::KOI8RCodePage sKOI8RCodePage;
	static qor::KOI8UCodePage sKOI8UCodePage;
	static qor::MacintoshCodePage sMacintoshCodePage;
	static qor::TIS620CodePage sTIS620CodePage;
	static qor::PTCP154CodePage sPTCP154CodePage;
	static qor::VisciiCodePage sVisciiCodePage;
	static qor::DECMCSCodePage sDECMCSCodePage;
	static qor::UTF16BECodePage sUTF16BECodePage;
	static qor::UTF32BECodePage sUTF32BECodePage;
	static qor::UTF32LECodePage sUTF32LECodePage;
	static qor::UCS2CodePage sUCS2CodePage;
	static qor::Unicode11CodePage sUnicode11CodePage;
	static qor::UnicodeASCIICodePage sUnicodeASCIICodePage;
	static qor::UnicodeLatin1CodePage sUnicodeLatin1CodePage;
	static qor::UnicodeJapaneseCodePage sUnicodeJapaneseCodePage;
	static qor::UCS4CodePage sUCS4CodePage;
	static qor::CESU8CodePage sCESU8CodePage;
	static qor::Unicode11UTF7CodePage sUnicode11UTF7CodePage;
	static qor::UTF7IMAPCodePage sUTF7IMAPCodePage;
	static qor::ShiftJISCodePage sShiftJISCodePage;
	static qor::Windows31JCodePage sWindows31JCodePage;
	static qor::EUCJPCodePage sEUCJPCodePage;
	static qor::EUCFixWidJapaneseCodePage sEUCFixWidJapaneseCodePage;
	static qor::KSC56011987CodePage sKSC56011987CodePage;
	static qor::Big5CodePage sBig5CodePage;
	static qor::GB231280CodePage sGB231280CodePage;
	static qor::GB2312CodePage sGB2312CodePage;
	static qor::GBKCodePage sGBKCodePage;
	static qor::GB18030CodePage sGB18030CodePage;
	static qor::VIQRCodePage sVIQRCodePage;

	static qor::CodePageRegEntry< char, qor::Mib::C > regCCodePage(&sCCodePage);
	static qor::CodePageRegEntry< char, qor::Mib::ASCII > regASCIICodePage(&sASCIICodePage);
	static qor::CodePageRegEntry< char16_t, qor::Mib::UTF16 > regUTF16CodePage(&sUTF16CodePage);
	static qor::CodePageRegEntry< char32_t, qor::Mib::UTF32 > regUTF32CodePage(&sUTF32CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin1 > regISOLatin1CodePage(&sISOLatin1CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::UTF8 > regUTF8CodePage(&sUTF8CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin2> regISOLatin2CodePage(&sISOLatin2CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin3> regISO8859_3CodePage(&sISO8859_3CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin4> regISO8859_4CodePage(&sISO8859_4CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin15 > regISOLatin15CodePage(&sISOLatin15CodePage);
	static qor::CodePageRegEntry< char16_t, qor::Mib::UTF16LE > regUTF16LECodePage(&sUTF16LECodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::EUCKR > regEUCKRCodePage(&sEUCKRCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::UTF7 > regUTF7CodePage(&sUTF7CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatinCyrillic > regISOLatinCyrillicCodePage(&sISOLatinCyrillicCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatinArabic > regISOLatinArabicCodePage(&sISOLatinArabicCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatinGreek > regISOLatinGreekCodePage(&sISOLatinGreekCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatinHebrew > regISOLatinHebrewCodePage(&sISOLatinHebrewCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin5 > regISOLatin5CodePage(&sISOLatin5CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin6 > regISOLatin6CodePage(&sISOLatin6CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin13 > regISOLatin13CodePage(&sISOLatin13CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin14 > regISOLatin14CodePage(&sISOLatin14CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOLatin16 > regISOLatin16CodePage(&sISOLatin16CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows1250 > regWindows1250CodePage(&sWindows1250CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows1251 > regWindows1251CodePage(&sWindows1251CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows1252 > regWindows1252CodePage(&sWindows1252CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows1253 > regWindows1253CodePage(&sWindows1253CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows1254 > regWindows1254CodePage(&sWindows1254CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows1255 > regWindows1255CodePage(&sWindows1255CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows1256 > regWindows1256CodePage(&sWindows1256CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows1257 > regWindows1257CodePage(&sWindows1257CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows1258 > regWindows1258CodePage(&sWindows1258CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows874 > regWindows874CodePage(&sWindows874CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::KOI8R > regKOI8RCodePage(&sKOI8RCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::KOI8U > regKOI8UCodePage(&sKOI8UCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Macintosh > regMacintoshCodePage(&sMacintoshCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::TIS620 > regTIS620CodePage(&sTIS620CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::PTCP154 > regPTCP154CodePage(&sPTCP154CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::VISCII > regVisciiCodePage(&sVisciiCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::DECMCS > regDECMCSCodePage(&sDECMCSCodePage);
	static qor::CodePageRegEntry< char16_t, qor::Mib::UTF16BE > regUTF16BECodePage(&sUTF16BECodePage);
	static qor::CodePageRegEntry< char32_t, qor::Mib::UTF32BE > regUTF32BECodePage(&sUTF32BECodePage);
	static qor::CodePageRegEntry< char32_t, qor::Mib::UTF32LE > regUTF32LECodePage(&sUTF32LECodePage);
	static qor::CodePageRegEntry< char16_t, qor::Mib::Unicode > regUCS2CodePage(&sUCS2CodePage);
	static qor::CodePageRegEntry< char16_t, qor::Mib::Unicode11 > regUnicode11CodePage(&sUnicode11CodePage);
	static qor::CodePageRegEntry< char16_t, qor::Mib::UnicodeASCII > regUnicodeASCIICodePage(&sUnicodeASCIICodePage);
	static qor::CodePageRegEntry< char16_t, qor::Mib::UnicodeLatin1 > regUnicodeLatin1CodePage(&sUnicodeLatin1CodePage);
	static qor::CodePageRegEntry< char16_t, qor::Mib::UnicodeJapanese > regUnicodeJapaneseCodePage(&sUnicodeJapaneseCodePage);
	static qor::CodePageRegEntry< char32_t, qor::Mib::UCS4 > regUCS4CodePage(&sUCS4CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::CESU8 > regCESU8CodePage(&sCESU8CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Unicode11UTF7 > regUnicode11UTF7CodePage(&sUnicode11UTF7CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::UTF7IMAP > regUTF7IMAPCodePage(&sUTF7IMAPCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ShiftJIS > regShiftJISCodePage(&sShiftJISCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Windows31J > regWindows31JCodePage(&sWindows31JCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::EUCPkdFmtJapanese > regEUCJPCodePage(&sEUCJPCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::EUCFixWidJapanese > regEUCFixWidJapaneseCodePage(&sEUCFixWidJapaneseCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::KSC56011987 > regKSC56011987CodePage(&sKSC56011987CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::Big5 > regBig5CodePage(&sBig5CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO58GB231280 > regGB231280CodePage(&sGB231280CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::GB2312 > regGB2312CodePage(&sGB2312CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::GBK > regGBKCodePage(&sGBKCodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::GB18030 > regGB18030CodePage(&sGB18030CodePage);
	static qor::CodePageRegEntry< char8_t, qor::Mib::VIQR > regVIQRCodePage(&sVIQRCodePage);

	return QORModule;
}