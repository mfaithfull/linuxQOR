// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso5428greek.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO5428GREEK
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO5428GREEK

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO5428GreekCodePage : public CodePage< char8_t, Mib::ISO5428Greek >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO5428GreekCodePage();
		ISO5428GreekCodePage& operator = (const ISO5428GreekCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO5428GreekCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO5428Greek>
	{
		typedef ISO5428GreekCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO5428GREEK