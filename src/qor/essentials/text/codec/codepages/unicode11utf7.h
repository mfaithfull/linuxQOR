// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/unicode11utf7.md

#ifndef QOR_PP_H_TEXT_CODEC_UNICODE11UTF7
#define QOR_PP_H_TEXT_CODEC_UNICODE11UTF7

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Unicode11UTF7CodePage : public CodePage< char8_t, Mib::Unicode11UTF7 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Unicode11UTF7CodePage();
		Unicode11UTF7CodePage& operator = (const Unicode11UTF7CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Unicode11UTF7CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Unicode11UTF7>
	{
		typedef Unicode11UTF7CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UNICODE11UTF7