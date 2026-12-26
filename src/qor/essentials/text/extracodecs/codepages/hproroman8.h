// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/hproroman8.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_HPROMAN8
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_HPROMAN8

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) HPRoman8CodePage : public CodePage< char8_t, Mib::HPRoman8 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) HPRoman8CodePage();
		HPRoman8CodePage& operator = (const HPRoman8CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~HPRoman8CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::HPRoman8>
	{
		typedef HPRoman8CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_HPROMAN8