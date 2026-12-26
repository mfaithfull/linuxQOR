// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso151cuba.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO151CUBA
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO151CUBA

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO151CubaCodePage : public CodePage< char8_t, Mib::ISO151Cuba >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO151CubaCodePage();
		ISO151CubaCodePage& operator = (const ISO151CubaCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO151CubaCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO151Cuba>
	{
		typedef ISO151CubaCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO151CUBA