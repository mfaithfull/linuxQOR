// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/euckr.md

#ifndef QOR_PP_H_TEXT_CODEC_EUCKR
#define QOR_PP_H_TEXT_CODEC_EUCKR

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) EUCKRCodePage : public CodePage< char8_t, Mib::EUCKR >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) EUCKRCodePage();
		EUCKRCodePage& operator = (const EUCKRCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~EUCKRCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::EUCKR>
	{
		typedef EUCKRCodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_EUCKR