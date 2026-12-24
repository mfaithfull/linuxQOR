// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/ucs4.md

#ifndef QOR_PP_H_TEXT_CODEC_UCS4
#define QOR_PP_H_TEXT_CODEC_UCS4

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) UCS4CodePage : public CodePage< char32_t, Mib::UCS4 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) UCS4CodePage();
		UCS4CodePage& operator = (const UCS4CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~UCS4CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char32_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char32_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::UCS4>
	{
		typedef UCS4CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UCS4