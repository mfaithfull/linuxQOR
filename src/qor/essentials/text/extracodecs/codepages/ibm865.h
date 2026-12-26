// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ibm865.md

#ifndef QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM865
#define QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM865

#include "../../codec/codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_EXTRACODECS) IBM865CodePage : public CodePage< char8_t, Mib::IBM865 >
	{
	public:

		qor_pp_module_interface(QOR_EXTRACODECS) IBM865CodePage();
		IBM865CodePage& operator = (const IBM865CodePage&) = delete;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual ~IBM865CodePage();

		qor_pp_module_interface(QOR_EXTRACODECS) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_EXTRACODECS) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::IBM865>
	{
		typedef IBM865CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_EXTRA_CODECS_CODEPAGES_IBM865