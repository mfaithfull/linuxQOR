// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ebcdicfisea.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICFISEA
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICFISEA

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) EBCDICFISEACodePage : public CodePage< char8_t, Mib::EBCDICFISEA >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) EBCDICFISEACodePage();
		EBCDICFISEACodePage& operator = (const EBCDICFISEACodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~EBCDICFISEACodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::EBCDICFISEA>
	{
		typedef EBCDICFISEACodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICFISEA