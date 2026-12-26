// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso646danish.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO646DANISH
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO646DANISH

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO646DanishCodePage : public CodePage< char8_t, Mib::ISO646Danish >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO646DanishCodePage();
		ISO646DanishCodePage& operator = (const ISO646DanishCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO646DanishCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO646Danish>
	{
		typedef ISO646DanishCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO646DANISH