// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso17spanish.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO17SPANISH
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO17SPANISH

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO17SpanishCodePage : public CodePage< char8_t, Mib::ISO17Spanish >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO17SpanishCodePage();
		ISO17SpanishCodePage& operator = (const ISO17SpanishCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO17SpanishCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO17Spanish>
	{
		typedef ISO17SpanishCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO17SPANISH
