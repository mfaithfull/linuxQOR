// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ebcdicus.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICUS
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICUS

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) EBCDICUSCodePage : public CodePage< char8_t, Mib::EBCDICUS >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) EBCDICUSCodePage();
		EBCDICUSCodePage& operator = (const EBCDICUSCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~EBCDICUSCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::EBCDICUS>
	{
		typedef EBCDICUSCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICUS