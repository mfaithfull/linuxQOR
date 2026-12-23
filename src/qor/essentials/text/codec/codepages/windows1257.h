// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/windows1257.md

#ifndef QOR_PP_H_TEXT_CODEC_WINDOWS1257
#define QOR_PP_H_TEXT_CODEC_WINDOWS1257

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Windows1257CodePage : public CodePage< char8_t, Mib::Windows1257 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Windows1257CodePage();
		Windows1257CodePage& operator = (const Windows1257CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Windows1257CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Windows1257>
	{
		typedef Windows1257CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_WINDOWS1257
