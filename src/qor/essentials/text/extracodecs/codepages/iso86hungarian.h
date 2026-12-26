// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso86hungarian.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO86HUNGARIAN
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO86HUNGARIAN

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO86HungarianCodePage : public CodePage< char8_t, Mib::ISO86Hungarian >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO86HungarianCodePage();
		ISO86HungarianCodePage& operator = (const ISO86HungarianCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO86HungarianCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO86Hungarian>
	{
		typedef ISO86HungarianCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO86HUNGARIAN