// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/isolatinhebrew.md

#ifndef QOR_PP_H_TEXT_CODEC_ISOLATINHEBREW
#define QOR_PP_H_TEXT_CODEC_ISOLATINHEBREW

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) ISOLatinHebrewCodePage : public CodePage< char8_t, Mib::ISOLatinHebrew >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) ISOLatinHebrewCodePage();
		ISOLatinHebrewCodePage& operator = (const ISOLatinHebrewCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~ISOLatinHebrewCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::ISOLatinHebrew>
	{
		typedef ISOLatinHebrewCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_ISOLATINHEBREW
