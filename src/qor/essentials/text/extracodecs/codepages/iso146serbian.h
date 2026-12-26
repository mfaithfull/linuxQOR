// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso146serbian.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO146SERBIAN
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO146SERBIAN

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO146SerbianCodePage : public CodePage< char8_t, Mib::ISO146Serbian >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO146SerbianCodePage();
		ISO146SerbianCodePage& operator = (const ISO146SerbianCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO146SerbianCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO146Serbian>
	{
		typedef ISO146SerbianCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO146SERBIAN