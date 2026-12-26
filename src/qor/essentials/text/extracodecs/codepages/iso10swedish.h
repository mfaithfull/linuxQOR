// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso10swedish.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO10SWEDISH
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO10SWEDISH

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO10SwedishCodePage : public CodePage< char8_t, Mib::ISO10Swedish >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO10SwedishCodePage();
		ISO10SwedishCodePage& operator = (const ISO10SwedishCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO10SwedishCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO10Swedish>
	{
		typedef ISO10SwedishCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO10SWEDISH