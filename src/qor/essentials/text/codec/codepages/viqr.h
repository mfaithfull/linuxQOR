// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/viqr.md

#ifndef QOR_PP_H_TEXT_CODEC_VIQR
#define QOR_PP_H_TEXT_CODEC_VIQR

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) VIQRCodePage : public CodePage< char8_t, Mib::VIQR >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) VIQRCodePage();
		VIQRCodePage& operator = (const VIQRCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~VIQRCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::VIQR>
	{
		typedef VIQRCodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_VIQR