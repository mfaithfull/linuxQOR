// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/dkus.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_DKUS
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_DKUS

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) DKUSCodePage : public CodePage< char8_t, Mib::DKUS >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) DKUSCodePage();
		DKUSCodePage& operator = (const DKUSCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~DKUSCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::DKUS>
	{
		typedef DKUSCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_DKUS