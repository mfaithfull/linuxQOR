// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso150greekccitt.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO150GREEKCCITT
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO150GREEKCCITT

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO150GreekCCITTCodePage : public CodePage< char8_t, Mib::ISO150GreekCCITT >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO150GreekCCITTCodePage();
		ISO150GreekCCITTCodePage& operator = (const ISO150GreekCCITTCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO150GreekCCITTCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO150GreekCCITT>
	{
		typedef ISO150GreekCCITTCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO150GREEKCCITT