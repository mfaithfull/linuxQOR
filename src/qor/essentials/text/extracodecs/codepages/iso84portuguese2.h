// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso84portuguese2.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO84PORTUGUESE2
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO84PORTUGUESE2

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO84Portuguese2CodePage : public CodePage< char8_t, Mib::ISO84Portuguese2 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO84Portuguese2CodePage();
		ISO84Portuguese2CodePage& operator = (const ISO84Portuguese2CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO84Portuguese2CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO84Portuguese2>
	{
		typedef ISO84Portuguese2CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO84PORTUGUESE2