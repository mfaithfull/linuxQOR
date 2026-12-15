// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codepage/codepagebase.md


#ifndef QOR_PP_H_TEXT_CODEPAGE_BASE
#define QOR_PP_H_TEXT_CODEPAGE_BASE

#include "codepoint.h"

namespace qor{

	enum class Mib
	{
		C = 0,
		ASCII = 3,
		ISOLatin1,
		ISOLatin2,
		ISOLatin3,
		ISOLatin4,
		ISOLatinCyrillic,
		ISOLatinArabic,
		ISOLatinGreek,
		ISOLatinHebrew,
		ISOLatin5,
		ISOLatin6,
		ISOTextComm,
		HalfWidthKatakana,
		JISEncoding,
		ShiftJIS,
		EUCPkdFmtJapanese,
		EUCFixWidJapanese,
		ISO4UnitedKingdom,
		ISO11SwedishForNames,
		ISO15Italian,
		ISO17Spanish,
		ISO21German,
		ISO60Norwegian1,
		ISO69French,
		ISO10646UTF1,
		ISO646basic1983,
		INVARIANT,
		ISO2IntlRefVersion,
		NATSSEFI,
		NATSSEFIADD,
		NATSDANO,
		NATSDANOADD,
		ISO10Swedish,
		KSC56011987,
		ISO2022KR,
		EUCKR,
		ISO2022JP,
		ISO2022JP2,
		ISO13JISC6220jp,
		ISO14JISC6220ro,
		ISO16Portuguese,
		ISO18Greek7Old,
		ISO19LatinGreek,
		ISO25French,
		ISO27LatinGreek1,
		ISO5427Cyrillic,
		ISO42JISC62261978,
		ISO47BSViewdata,
		ISO49INIS,
		ISO50INIS8,
		ISO51INISCyrillic,
		ISO54271981,
		ISO5428Greek,
		ISO57GB1988,
		ISO58GB231280,
		ISO61Norwegian2,
		ISO70VideotexSupp1,
		ISO84Portuguese2,
		ISO85Spanish2,
		ISO86Hungarian,
		ISO87JISX0208,
		ISO88Greek7,
		ISO89ASMO449,
		ISO90,
		ISO91JISC62291984a,
		ISO92JISC62991984b,
		ISO93JIS62291984badd,
		ISO94JIS62291984hand,
		ISO95JIS62291984handadd,
		ISO96JISC62291984kana,
		ISO2033,
		ISO99NAPLPS,
		ISO102T617bit,
		ISO103T618bit,
		ISO111ECMACyrillic,
		ISO121Canadian1,
		ISO122Canadian2,
		ISO123CSAZ24341985gr,
		ISO88596E,
		ISO88596I,
		ISO128T101G2,
		ISO88598E,
		ISO88598I,
		ISO139CSN369103,
		ISO141JUSIB1002,
		ISO143IECP271,
		ISO146Serbian,
		ISO147Macedonian,
		ISO150GreekCCITT,
		ISO151Cuba,
		ISO6937Add,
		ISO153GOST1976874,
		ISO8859Supp,
		ISO10367Box,
		ISO158Lap,
		ISO159JISX02121990,
		ISO646Danish,
		USDK,
		DKUS,
		KSC5636,
		Unicode11UTF7,
		ISO2022CN,
		ISO2022CNEXT,
		UTF8,//106
		Unicode = 1000,
		UTF16 = 1015,
		UTF32 = 1017,			
	};

	template< typename C >
	struct AbstractCharacterCodec
	{
		virtual inline bool Encode(const CodePoint & codePoint, C*& space, size_t& available) const = 0;
		virtual inline CodePoint Decode(const C*& chars, size_t& available) const = 0;

		AbstractCharacterCodec& operator = (const AbstractCharacterCodec&) = delete;
	};

	template< typename C, Mib M >
	class CodePageBase : public AbstractCharacterCodec< C >
	{
	public:
		
		CodePageBase() = default;
		virtual ~CodePageBase() = default;
		virtual inline bool Encode(const CodePoint & codePoint, C*& space, size_t& available) const = 0;
		virtual inline CodePoint Decode(const C*& chars, size_t& available) const = 0;
		
		static Mib inline GetMib()
		{ 
			return M;
		}		

	private:
		CodePageBase(const CodePageBase&) = delete;
		CodePageBase& operator = (const CodePageBase&) = delete;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEPAGE_BASE
