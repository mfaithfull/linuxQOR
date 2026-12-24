// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/tis620.md

#ifndef QOR_PP_H_TEXT_CODEC_TIS620
#define QOR_PP_H_TEXT_CODEC_TIS620

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) TIS620CodePage : public CodePage< char8_t, Mib::TIS620 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) TIS620CodePage();
		TIS620CodePage& operator = (const TIS620CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~TIS620CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::TIS620>
	{
		typedef TIS620CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_TIS620
