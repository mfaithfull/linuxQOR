// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ebcdicatde.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICATDE
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICATDE

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) EBCDICATDECodePage : public CodePage< char8_t, Mib::EBCDICATDE >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) EBCDICATDECodePage();
		EBCDICATDECodePage& operator = (const EBCDICATDECodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~EBCDICATDECodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::EBCDICATDE>
	{
		typedef EBCDICATDECodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICATDE