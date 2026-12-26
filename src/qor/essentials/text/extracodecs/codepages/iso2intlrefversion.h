// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso2intlrefversion.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO2INTLREFVERSION
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO2INTLREFVERSION

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO2IntlRefVersionCodePage : public CodePage< char8_t, Mib::ISO2IntlRefVersion >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO2IntlRefVersionCodePage();
		ISO2IntlRefVersionCodePage& operator = (const ISO2IntlRefVersionCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO2IntlRefVersionCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO2IntlRefVersion>
	{
		typedef ISO2IntlRefVersionCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO2INTLREFVERSION