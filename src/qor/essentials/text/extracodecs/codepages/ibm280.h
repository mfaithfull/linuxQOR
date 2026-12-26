// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ibm280.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM280
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM280

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) IBM280CodePage : public CodePage< char8_t, Mib::IBM280 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) IBM280CodePage();
		IBM280CodePage& operator = (const IBM280CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~IBM280CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::IBM280>
	{
		typedef IBM280CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM280
