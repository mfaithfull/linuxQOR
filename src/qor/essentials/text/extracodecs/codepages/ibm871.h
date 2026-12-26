// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ibm871.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM871
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM871

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) IBM871CodePage : public CodePage< char8_t, Mib::IBM871 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) IBM871CodePage();
		IBM871CodePage& operator = (const IBM871CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~IBM871CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::IBM871>
	{
		typedef IBM871CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM871