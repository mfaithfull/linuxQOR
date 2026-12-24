// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/viscii.md

#ifndef QOR_PP_H_TEXT_CODEC_VISCII
#define QOR_PP_H_TEXT_CODEC_VISCII

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) VisciiCodePage : public CodePage< char8_t, Mib::VISCII >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) VisciiCodePage();
		VisciiCodePage& operator = (const VisciiCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~VisciiCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::VISCII>
	{
		typedef VisciiCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_VISCII
