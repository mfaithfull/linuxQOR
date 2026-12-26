// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso18greek7old.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO18GREEK7OLD
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO18GREEK7OLD

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO18Greek7OldCodePage : public CodePage< char8_t, Mib::ISO18Greek7Old >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO18Greek7OldCodePage();
		ISO18Greek7OldCodePage& operator = (const ISO18Greek7OldCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO18Greek7OldCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO18Greek7Old>
	{
		typedef ISO18Greek7OldCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO18GREEK7OLD