// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/gb231280.md

#ifndef QOR_PP_H_TEXT_CODEC_GB231280
#define QOR_PP_H_TEXT_CODEC_GB231280

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) GB231280CodePage : public CodePage< char8_t, Mib::ISO58GB231280 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) GB231280CodePage();
		GB231280CodePage& operator = (const GB231280CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~GB231280CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::ISO58GB231280>
	{
		typedef GB231280CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_GB231280