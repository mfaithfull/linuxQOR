// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/isolatin13.md

#ifndef QOR_PP_H_TEXT_CODEC_ISOLATIN13
#define QOR_PP_H_TEXT_CODEC_ISOLATIN13

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) ISOLatin13CodePage : public CodePage< char8_t, Mib::ISOLatin13 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) ISOLatin13CodePage();
		ISOLatin13CodePage& operator = (const ISOLatin13CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~ISOLatin13CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::ISOLatin13>
	{
		typedef ISOLatin13CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_ISOLATIN13
