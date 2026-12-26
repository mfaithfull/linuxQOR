// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso14jisc6220ro.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO14JISC6220RO
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO14JISC6220RO

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO14JISC6220roCodePage : public CodePage< char8_t, Mib::ISO14JISC6220ro >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO14JISC6220roCodePage();
		ISO14JISC6220roCodePage& operator = (const ISO14JISC6220roCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO14JISC6220roCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO14JISC6220ro>
	{
		typedef ISO14JISC6220roCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO14JISC6220RO