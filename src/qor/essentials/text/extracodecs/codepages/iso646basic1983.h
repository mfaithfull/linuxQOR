// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso646basic1983.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO646BASIC1983
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO646BASIC1983

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO646basic1983CodePage : public CodePage< char8_t, Mib::ISO646basic1983 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO646basic1983CodePage();
		ISO646basic1983CodePage& operator = (const ISO646basic1983CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO646basic1983CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO646basic1983>
	{
		typedef ISO646basic1983CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO646BASIC1983