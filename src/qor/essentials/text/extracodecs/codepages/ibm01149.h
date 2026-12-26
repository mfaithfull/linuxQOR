// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ibm01149.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM01149
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM01149

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) IBM01149CodePage : public CodePage< char8_t, Mib::IBM01149 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) IBM01149CodePage();
		IBM01149CodePage& operator = (const IBM01149CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~IBM01149CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::IBM01149>
	{
		typedef IBM01149CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM01149