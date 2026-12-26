// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ibm037.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM037
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM037

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) IBM037CodePage : public CodePage< char8_t, Mib::IBM037 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) IBM037CodePage();
		IBM037CodePage& operator = (const IBM037CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~IBM037CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::IBM037>
	{
		typedef IBM037CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM037