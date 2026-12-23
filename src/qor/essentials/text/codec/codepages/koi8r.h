// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/koi8r.md

#ifndef QOR_PP_H_TEXT_CODEC_KOI8R
#define QOR_PP_H_TEXT_CODEC_KOI8R

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) KOI8RCodePage : public CodePage< char8_t, Mib::KOI8R >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) KOI8RCodePage();
		KOI8RCodePage& operator = (const KOI8RCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~KOI8RCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::KOI8R>
	{
		typedef KOI8RCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_KOI8R
