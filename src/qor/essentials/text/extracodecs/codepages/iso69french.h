// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso69french.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO69FRENCH
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO69FRENCH

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO69FrenchCodePage : public CodePage< char8_t, Mib::ISO69French >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO69FrenchCodePage();
		ISO69FrenchCodePage& operator = (const ISO69FrenchCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO69FrenchCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO69French>
	{
		typedef ISO69FrenchCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO69FRENCH
