// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso139csn369103.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO139CSN369103
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO139CSN369103

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO139CSN369103CodePage : public CodePage< char8_t, Mib::ISO139CSN369103 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO139CSN369103CodePage();
		ISO139CSN369103CodePage& operator = (const ISO139CSN369103CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO139CSN369103CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO139CSN369103>
	{
		typedef ISO139CSN369103CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO139CSN369103