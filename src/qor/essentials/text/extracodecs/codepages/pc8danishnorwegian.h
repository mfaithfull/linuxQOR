// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/pc8danishnorwegian.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_PC8DANISHNORWEGIAN
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_PC8DANISHNORWEGIAN

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) PC8DanishNorwegianCodePage : public CodePage< char8_t, Mib::PC8DanishNorwegian >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) PC8DanishNorwegianCodePage();
		PC8DanishNorwegianCodePage& operator = (const PC8DanishNorwegianCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~PC8DanishNorwegianCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::PC8DanishNorwegian>
	{
		typedef PC8DanishNorwegianCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_PC8DANISHNORWEGIAN