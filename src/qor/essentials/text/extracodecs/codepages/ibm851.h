// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ibm851.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM851
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM851

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) IBM851CodePage : public CodePage< char8_t, Mib::IBM851 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) IBM851CodePage();
		IBM851CodePage& operator = (const IBM851CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~IBM851CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::IBM851>
	{
		typedef IBM851CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM851