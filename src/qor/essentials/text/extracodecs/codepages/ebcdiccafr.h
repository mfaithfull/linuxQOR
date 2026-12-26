// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ebcdiccafr.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICCAFR
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICCAFR

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) EBCDICCAFRCodePage : public CodePage< char8_t, Mib::EBCDICCAFR >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) EBCDICCAFRCodePage();
		EBCDICCAFRCodePage& operator = (const EBCDICCAFRCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~EBCDICCAFRCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::EBCDICCAFR>
	{
		typedef EBCDICCAFRCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_EBCDICCAFR