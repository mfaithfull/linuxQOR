// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso27latingreek1.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO27LATINGREEK1
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO27LATINGREEK1

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO27LatinGreek1CodePage : public CodePage< char8_t, Mib::ISO27LatinGreek1 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO27LatinGreek1CodePage();
		ISO27LatinGreek1CodePage& operator = (const ISO27LatinGreek1CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO27LatinGreek1CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO27LatinGreek1>
	{
		typedef ISO27LatinGreek1CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO27LATINGREEK1