// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/unicode11.md

#ifndef QOR_PP_H_TEXT_CODEC_UNICODE11
#define QOR_PP_H_TEXT_CODEC_UNICODE11

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Unicode11CodePage : public CodePage< char16_t, Mib::Unicode11 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Unicode11CodePage();
		Unicode11CodePage& operator = (const Unicode11CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Unicode11CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char16_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Unicode11>
	{
		typedef Unicode11CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UNICODE11