// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/ksc56011987.md

#ifndef QOR_PP_H_TEXT_CODEC_KSC56011987
#define QOR_PP_H_TEXT_CODEC_KSC56011987

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) KSC56011987CodePage : public CodePage< char8_t, Mib::KSC56011987 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) KSC56011987CodePage();
		KSC56011987CodePage& operator = (const KSC56011987CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~KSC56011987CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::KSC56011987>
	{
		typedef KSC56011987CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_KSC56011987