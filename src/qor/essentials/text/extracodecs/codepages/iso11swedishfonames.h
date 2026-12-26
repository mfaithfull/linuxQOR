// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso11swedishfonames.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO11SWEDISHFONAMES
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO11SWEDISHFONAMES

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO11SwedishForNamesCodePage : public CodePage< char8_t, Mib::ISO11SwedishForNames >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO11SwedishForNamesCodePage();
		ISO11SwedishForNamesCodePage& operator = (const ISO11SwedishForNamesCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO11SwedishForNamesCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO11SwedishForNames>
	{
		typedef ISO11SwedishForNamesCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO11SWEDISHFONAMES
