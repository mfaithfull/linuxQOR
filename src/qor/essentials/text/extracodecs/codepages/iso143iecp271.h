// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso143iecp271.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO143IECP271
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO143IECP271

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO143IECP271CodePage : public CodePage< char8_t, Mib::ISO143IECP271 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO143IECP271CodePage();
		ISO143IECP271CodePage& operator = (const ISO143IECP271CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO143IECP271CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO143IECP271>
	{
		typedef ISO143IECP271CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO143IECP271