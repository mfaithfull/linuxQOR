// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/ptcp154.md

#ifndef QOR_PP_H_TEXT_CODEC_PTCP154
#define QOR_PP_H_TEXT_CODEC_PTCP154

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) PTCP154CodePage : public CodePage< char8_t, Mib::PTCP154 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) PTCP154CodePage();
		PTCP154CodePage& operator = (const PTCP154CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~PTCP154CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::PTCP154>
	{
		typedef PTCP154CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_PTCP154
