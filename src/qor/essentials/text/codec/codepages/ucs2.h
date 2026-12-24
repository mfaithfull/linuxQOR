// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/ucs2.md

#ifndef QOR_PP_H_TEXT_CODEC_UCS2
#define QOR_PP_H_TEXT_CODEC_UCS2

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) UCS2CodePage : public CodePage< char16_t, Mib::Unicode >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) UCS2CodePage();
		UCS2CodePage& operator = (const UCS2CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~UCS2CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char16_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Unicode>
	{
		typedef UCS2CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UCS2