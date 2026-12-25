// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/gbk.md

#ifndef QOR_PP_H_TEXT_CODEC_GBK
#define QOR_PP_H_TEXT_CODEC_GBK

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) GBKCodePage : public CodePage< char8_t, Mib::GBK >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) GBKCodePage();
		GBKCodePage& operator = (const GBKCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~GBKCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::GBK>
	{
		typedef GBKCodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_GBK