// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/gb2312.md

#ifndef QOR_PP_H_TEXT_CODEC_GB2312
#define QOR_PP_H_TEXT_CODEC_GB2312

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) GB2312CodePage : public CodePage< char8_t, Mib::GB2312 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) GB2312CodePage();
		GB2312CodePage& operator = (const GB2312CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~GB2312CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::GB2312>
	{
		typedef GB2312CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_GB2312