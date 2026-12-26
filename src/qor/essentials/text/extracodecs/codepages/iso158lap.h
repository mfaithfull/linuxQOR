// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso158lap.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO158LAP
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO158LAP

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO158LapCodePage : public CodePage< char8_t, Mib::ISO158Lap >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO158LapCodePage();
		ISO158LapCodePage& operator = (const ISO158LapCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO158LapCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO158Lap>
	{
		typedef ISO158LapCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO158LAP