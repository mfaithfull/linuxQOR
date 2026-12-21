// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/ascii.md

#ifndef QOR_PP_H_TEXT_CODEC_ASCII
#define QOR_PP_H_TEXT_CODEC_ASCII

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) ASCIICodePage : public CodePage< char, Mib::ASCII >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) ASCIICodePage();
		ASCIICodePage(const ASCIICodePage&) = delete;
		ASCIICodePage& operator = (const ASCIICodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~ASCIICodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::ASCII>
	{
		typedef ASCIICodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_ASCII