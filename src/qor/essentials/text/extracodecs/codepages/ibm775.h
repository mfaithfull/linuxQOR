// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ibm775.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM775
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM775

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) IBM775CodePage : public CodePage< char8_t, Mib::IBM775 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) IBM775CodePage();
		IBM775CodePage& operator = (const IBM775CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~IBM775CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::IBM775>
	{
		typedef IBM775CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM775