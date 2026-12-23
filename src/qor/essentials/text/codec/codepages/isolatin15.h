// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/isolatin15.md

#ifndef QOR_PP_H_TEXT_CODEC_ISOLATIN15
#define QOR_PP_H_TEXT_CODEC_ISOLATIN15

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) ISOLatin15CodePage : public CodePage< char8_t, Mib::ISOLatin15 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) ISOLatin15CodePage();
		ISOLatin15CodePage& operator = (const ISOLatin15CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~ISOLatin15CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::ISOLatin15>
	{
		typedef ISOLatin15CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_ISOLATIN15