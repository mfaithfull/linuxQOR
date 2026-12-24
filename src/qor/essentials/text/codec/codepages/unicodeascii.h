// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/unicodeascii.md

#ifndef QOR_PP_H_TEXT_CODEC_UNICODEASCII
#define QOR_PP_H_TEXT_CODEC_UNICODEASCII

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) UnicodeASCIICodePage : public CodePage< char16_t, Mib::UnicodeASCII >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) UnicodeASCIICodePage();
		UnicodeASCIICodePage& operator = (const UnicodeASCIICodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~UnicodeASCIICodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char16_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::UnicodeASCII>
	{
		typedef UnicodeASCIICodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UNICODEASCII