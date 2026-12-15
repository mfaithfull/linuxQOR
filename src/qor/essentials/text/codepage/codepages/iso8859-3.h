// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codepage/codepages/iso8859-3.md

#ifndef QOR_PP_H_TEXT_CODEPAGE_I8859_3
#define QOR_PP_H_TEXT_CODEPAGE_I8859_3

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_TEXT) ISO8859_3CodePage : public CodePage< char8_t, Mib::ISOLatin3 >
	{
	public:

		qor_pp_module_interface(QOR_TEXT) ISO8859_3CodePage();
		ISO8859_3CodePage(const ISO8859_3CodePage&) = delete;
		ISO8859_3CodePage& operator = (const ISO8859_3CodePage&) = delete;
		qor_pp_module_interface(QOR_TEXT) virtual ~ISO8859_3CodePage();

		qor_pp_module_interface(QOR_TEXT) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_TEXT) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::ISOLatin3>
	{
		typedef ISO8859_3CodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEPAGE_I8859_3