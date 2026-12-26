// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso88greek7.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO88GREEK7
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO88GREEK7

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO88Greek7CodePage : public CodePage< char8_t, Mib::ISO88Greek7 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO88Greek7CodePage();
		ISO88Greek7CodePage& operator = (const ISO88Greek7CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO88Greek7CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO88Greek7>
	{
		typedef ISO88Greek7CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO88GREEK7