// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/big5.md

#ifndef QOR_PP_H_TEXT_CODEC_BIG5
#define QOR_PP_H_TEXT_CODEC_BIG5

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Big5CodePage : public CodePage< char8_t, Mib::Big5 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Big5CodePage();
		Big5CodePage& operator = (const Big5CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Big5CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Big5>
	{
		typedef Big5CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_BIG5