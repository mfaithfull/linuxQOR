// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso57gb1988.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO57GB1988
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO57GB1988

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO57GB1988CodePage : public CodePage< char8_t, Mib::ISO57GB1988 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO57GB1988CodePage();
		ISO57GB1988CodePage& operator = (const ISO57GB1988CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO57GB1988CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO57GB1988>
	{
		typedef ISO57GB1988CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO57GB1988