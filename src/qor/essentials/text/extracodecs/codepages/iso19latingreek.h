// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso19latingreek.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO19LATINGREEK
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO19LATINGREEK

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO19LatinGreekCodePage : public CodePage< char8_t, Mib::ISO19LatinGreek >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO19LatinGreekCodePage();
		ISO19LatinGreekCodePage& operator = (const ISO19LatinGreekCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO19LatinGreekCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO19LatinGreek>
	{
		typedef ISO19LatinGreekCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO19LATINGREEK