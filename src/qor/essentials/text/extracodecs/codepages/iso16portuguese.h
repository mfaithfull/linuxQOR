// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso16portuguese.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO16PORTUGUESE
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO16PORTUGUESE

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO16PortugueseCodePage : public CodePage< char8_t, Mib::ISO16Portuguese >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO16PortugueseCodePage();
		ISO16PortugueseCodePage& operator = (const ISO16PortugueseCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO16PortugueseCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO16Portuguese>
	{
		typedef ISO16PortugueseCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO16PORTUGUESE