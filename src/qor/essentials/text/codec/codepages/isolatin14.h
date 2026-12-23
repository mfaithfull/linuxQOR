// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/isolatin14.md

#ifndef QOR_PP_H_TEXT_CODEC_ISOLATIN14
#define QOR_PP_H_TEXT_CODEC_ISOLATIN14

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) ISOLatin14CodePage : public CodePage< char8_t, Mib::ISOLatin14 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) ISOLatin14CodePage();
		ISOLatin14CodePage& operator = (const ISOLatin14CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~ISOLatin14CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::ISOLatin14>
	{
		typedef ISOLatin14CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_ISOLATIN14
