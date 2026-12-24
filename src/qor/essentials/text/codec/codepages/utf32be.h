// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/utf32be.md

#ifndef QOR_PP_H_TEXT_CODEC_UTF32BE
#define QOR_PP_H_TEXT_CODEC_UTF32BE

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) UTF32BECodePage : public CodePage< char32_t, Mib::UTF32BE >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) UTF32BECodePage();
		UTF32BECodePage& operator = (const UTF32BECodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~UTF32BECodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char32_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char32_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::UTF32BE>
	{
		typedef UTF32BECodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UTF32BE