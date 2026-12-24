// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/decmcs.md

#ifndef QOR_PP_H_TEXT_CODEC_DECMCS
#define QOR_PP_H_TEXT_CODEC_DECMCS

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) DECMCSCodePage : public CodePage< char8_t, Mib::DECMCS >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) DECMCSCodePage();
		DECMCSCodePage& operator = (const DECMCSCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~DECMCSCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::DECMCS>
	{
		typedef DECMCSCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_DECMCS
