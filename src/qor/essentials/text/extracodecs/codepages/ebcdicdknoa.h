// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ebcdicdknoa.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICDKNOA
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICDKNOA

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) EBCDICDKNOACodePage : public CodePage< char8_t, Mib::EBCDICDKNOA >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) EBCDICDKNOACodePage();
		EBCDICDKNOACodePage& operator = (const EBCDICDKNOACodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~EBCDICDKNOACodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::EBCDICDKNOA>
	{
		typedef EBCDICDKNOACodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICDKNOA