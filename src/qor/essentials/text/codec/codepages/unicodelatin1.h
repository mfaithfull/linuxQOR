// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/unicodelatin1.md

#ifndef QOR_PP_H_TEXT_CODEC_UNICODELATIN1
#define QOR_PP_H_TEXT_CODEC_UNICODELATIN1

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) UnicodeLatin1CodePage : public CodePage< char16_t, Mib::UnicodeLatin1 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) UnicodeLatin1CodePage();
		UnicodeLatin1CodePage& operator = (const UnicodeLatin1CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~UnicodeLatin1CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char16_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::UnicodeLatin1>
	{
		typedef UnicodeLatin1CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UNICODELATIN1