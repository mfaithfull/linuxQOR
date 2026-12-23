// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/macintosh.md

#ifndef QOR_PP_H_TEXT_CODEC_MACINTOSH
#define QOR_PP_H_TEXT_CODEC_MACINTOSH

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) MacintoshCodePage : public CodePage< char8_t, Mib::Macintosh >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) MacintoshCodePage();
		MacintoshCodePage& operator = (const MacintoshCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~MacintoshCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Macintosh>
	{
		typedef MacintoshCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_MACINTOSH
