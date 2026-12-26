// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso60norwegian1.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO60NORWEGIAN1
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO60NORWEGIAN1

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO60Norwegian1CodePage : public CodePage< char8_t, Mib::ISO60Norwegian1 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO60Norwegian1CodePage();
		ISO60Norwegian1CodePage& operator = (const ISO60Norwegian1CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO60Norwegian1CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO60Norwegian1>
	{
		typedef ISO60Norwegian1CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO60NORWEGIAN1
