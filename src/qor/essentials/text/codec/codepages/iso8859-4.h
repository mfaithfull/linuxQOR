// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/iso8859-4.md

#ifndef QOR_PP_H_TEXT_CODEC_I8859_4
#define QOR_PP_H_TEXT_CODEC_I8859_4

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) ISO8859_4CodePage : public CodePage< char8_t, Mib::ISOLatin4 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) ISO8859_4CodePage();
		ISO8859_4CodePage& operator = (const ISO8859_4CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~ISO8859_4CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::ISOLatin4>
	{
		typedef ISO8859_4CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_I8859_4