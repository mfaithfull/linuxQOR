// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/utf16be.md

#ifndef QOR_PP_H_TEXT_CODEC_UTF16BE
#define QOR_PP_H_TEXT_CODEC_UTF16BE

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) UTF16BECodePage : public CodePage< char16_t, Mib::UTF16BE >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) UTF16BECodePage();
		UTF16BECodePage& operator = (const UTF16BECodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~UTF16BECodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char16_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::UTF16BE>
	{
		typedef UTF16BECodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UTF16BE