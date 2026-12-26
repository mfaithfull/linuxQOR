// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso51iniscyrillic.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO51INISCYRILLIC
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO51INISCYRILLIC

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO51INISCyrillicCodePage : public CodePage< char8_t, Mib::ISO51INISCyrillic >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO51INISCyrillicCodePage();
		ISO51INISCyrillicCodePage& operator = (const ISO51INISCyrillicCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO51INISCyrillicCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO51INISCyrillic>
	{
		typedef ISO51INISCyrillicCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO51INISCYRILLIC