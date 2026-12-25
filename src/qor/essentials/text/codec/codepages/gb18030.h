// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/gb18030.md

#ifndef QOR_PP_H_TEXT_CODEC_GB18030
#define QOR_PP_H_TEXT_CODEC_GB18030

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) GB18030CodePage : public CodePage< char8_t, Mib::GB18030 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) GB18030CodePage();
		GB18030CodePage& operator = (const GB18030CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~GB18030CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::GB18030>
	{
		typedef GB18030CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_GB18030