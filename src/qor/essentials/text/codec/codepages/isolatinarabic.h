// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/isolatinarabic.md

#ifndef QOR_PP_H_TEXT_CODEC_ISOLATINARABIC
#define QOR_PP_H_TEXT_CODEC_ISOLATINARABIC

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) ISOLatinArabicCodePage : public CodePage< char8_t, Mib::ISOLatinArabic >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) ISOLatinArabicCodePage();
		ISOLatinArabicCodePage& operator = (const ISOLatinArabicCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~ISOLatinArabicCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::ISOLatinArabic>
	{
		typedef ISOLatinArabicCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_ISOLATINARABIC
