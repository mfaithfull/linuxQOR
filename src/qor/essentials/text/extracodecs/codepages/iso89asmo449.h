// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso89asmo449.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO89ASMO449
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO89ASMO449

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) ISO89ASMO449CodePage : public CodePage< char8_t, Mib::ISO89ASMO449 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) ISO89ASMO449CodePage();
		ISO89ASMO449CodePage& operator = (const ISO89ASMO449CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~ISO89ASMO449CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
	};

	template<>
	struct charset_of<Mib::ISO89ASMO449>
	{
		typedef ISO89ASMO449CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_ISO89ASMO449