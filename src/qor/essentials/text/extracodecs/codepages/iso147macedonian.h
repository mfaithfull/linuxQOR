// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso147macedonian.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO147MACEDONIAN
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO147MACEDONIAN

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO147MacedonianCodePage : public CodePage< char8_t, Mib::ISO147Macedonian >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO147MacedonianCodePage();
		ISO147MacedonianCodePage& operator = (const ISO147MacedonianCodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO147MacedonianCodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO147Macedonian>
	{
		typedef ISO147MacedonianCodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO147MACEDONIAN