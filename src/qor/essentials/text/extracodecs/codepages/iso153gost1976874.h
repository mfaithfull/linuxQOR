// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso153gost1976874.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO153GOST1976874
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO153GOST1976874

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO153GOST1976874CodePage : public CodePage< char8_t, Mib::ISO153GOST1976874 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO153GOST1976874CodePage();
		ISO153GOST1976874CodePage& operator = (const ISO153GOST1976874CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO153GOST1976874CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO153GOST1976874>
	{
		typedef ISO153GOST1976874CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO153GOST1976874