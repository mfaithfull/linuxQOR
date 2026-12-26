// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso111ecmacyrillic.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO111ECMACYRILLIC
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO111ECMACYRILLIC

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO111ECMACyrillicCodePage : public CodePage< char8_t, Mib::ISO111ECMACyrillic >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO111ECMACyrillicCodePage();
		ISO111ECMACyrillicCodePage& operator = (const ISO111ECMACyrillicCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO111ECMACyrillicCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO111ECMACyrillic>
	{
		typedef ISO111ECMACyrillicCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO111ECMACYRILLIC