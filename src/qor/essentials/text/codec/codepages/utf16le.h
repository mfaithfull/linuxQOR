// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/utf16le.md

#ifndef QOR_PP_H_TEXT_CODEC_UTF16LE
#define QOR_PP_H_TEXT_CODEC_UTF16LE

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) UTF16LECodePage : public CodePage< char16_t, Mib::UTF16LE >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) UTF16LECodePage();
		UTF16LECodePage& operator = (const UTF16LECodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~UTF16LECodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char16_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::UTF16LE>
	{
		typedef UTF16LECodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UTF16LE