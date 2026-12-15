// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codepage/codepages/c.md

#ifndef QOR_PP_H_TEXT_CODEPAGE_C
#define QOR_PP_H_TEXT_CODEPAGE_C

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_TEXT) CCodePage : public CodePage< char, Mib::C >
	{
	public:

		qor_pp_module_interface(QOR_TEXT) CCodePage();
		CCodePage(const CCodePage&) = delete;
		CCodePage& operator = (const CCodePage&) = delete;
		qor_pp_module_interface(QOR_TEXT) virtual ~CCodePage();

		qor_pp_module_interface(QOR_TEXT) virtual bool Encode(const CodePoint & codePoint, char*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_TEXT) virtual CodePoint Decode(const char*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::C>
	{
		typedef CCodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEPAGE_C